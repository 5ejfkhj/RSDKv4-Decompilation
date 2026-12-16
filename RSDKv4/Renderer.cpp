#include "RetroEngine.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

float retroVertexList[40];
float screenBufferVertexList[40];

int vertexListSize = 0;
DrawVertex drawVertexList[DRAWVERTEX_COUNT];
ushort drawIndexList[DRAWINDEX_COUNT];

byte vertexR = 0xFF;
byte vertexG = 0xFF;
byte vertexB = 0xFF;

TextureInfo textureList[TEXTURE_COUNT];
MeshInfo meshList[MESH_COUNT];

int renderStateCount = 0;
RenderState renderStateList[RENDERSTATE_COUNT];
RenderState currentRenderState;

void SetIdentityMatrixF(MatrixF *matrix)
{
    matrix->values[0][0] = 1.0f;
    matrix->values[0][1] = 0.0f;
    matrix->values[0][2] = 0.0f;
    matrix->values[0][3] = 0.0f;
    matrix->values[1][0] = 0.0f;
    matrix->values[1][1] = 1.0f;
    matrix->values[1][2] = 0.0f;
    matrix->values[1][3] = 0.0f;
    matrix->values[2][0] = 0.0f;
    matrix->values[2][1] = 0.0f;
    matrix->values[2][2] = 1.0f;
    matrix->values[2][3] = 0.0f;
    matrix->values[3][0] = 0.0f;
    matrix->values[3][1] = 0.0f;
    matrix->values[3][2] = 0.0f;
    matrix->values[3][3] = 1.0f;
}
void MatrixMultiplyF(MatrixF *matrixA, MatrixF *matrixB)
{
    float output[16];

    for (int i = 0; i < 0x10; ++i) {
        uint rowA = i / 4;
        uint rowB = i % 4;
        output[i] = (matrixA->values[rowA][3] * matrixB->values[3][rowB]) + (matrixA->values[rowA][2] * matrixB->values[2][rowB])
                    + (matrixA->values[rowA][1] * matrixB->values[1][rowB]) + (matrixA->values[rowA][0] * matrixB->values[0][rowB]);
    }

    for (int i = 0; i < 0x10; ++i) matrixA->values[i / 4][i % 4] = output[i];
}
void MatrixTranslateXYZF(MatrixF *matrix, float x, float y, float z)
{
    matrix->values[0][0] = 1.0f;
    matrix->values[0][1] = 0.0f;
    matrix->values[0][2] = 0.0f;
    matrix->values[0][3] = 0.0f;
    matrix->values[1][0] = 0.0f;
    matrix->values[1][1] = 1.0f;
    matrix->values[1][2] = 0.0f;
    matrix->values[1][3] = 0.0f;
    matrix->values[2][0] = 0.0f;
    matrix->values[2][1] = 0.0f;
    matrix->values[2][2] = 1.0f;
    matrix->values[2][3] = 0.0f;
    matrix->values[3][0] = x;
    matrix->values[3][1] = y;
    matrix->values[3][2] = z;
    matrix->values[3][3] = 1.0f;
}
void MatrixScaleXYZF(MatrixF *matrix, float scaleX, float scaleY, float scaleZ)
{
    matrix->values[0][0] = scaleX;
    matrix->values[0][1] = 0.0f;
    matrix->values[0][2] = 0.0f;
    matrix->values[0][3] = 0.0f;
    matrix->values[1][0] = 0.0f;
    matrix->values[1][1] = scaleY;
    matrix->values[1][2] = 0.0f;
    matrix->values[1][3] = 0.0f;
    matrix->values[2][0] = 0.0f;
    matrix->values[2][1] = 0.0f;
    matrix->values[2][2] = scaleZ;
    matrix->values[2][3] = 0.0f;
    matrix->values[3][0] = 0.0f;
    matrix->values[3][1] = 0.0f;
    matrix->values[3][2] = 0.0f;
    matrix->values[3][3] = 1.0f;
}
void MatrixRotateXF(MatrixF *matrix, float angle)
{
    float sine           = sinf(angle);
    float cosine         = cosf(angle);
    matrix->values[0][0] = 1.0f;
    matrix->values[0][1] = 0.0f;
    matrix->values[0][2] = 0.0f;
    matrix->values[0][3] = 0.0f;
    matrix->values[1][0] = 0.0f;
    matrix->values[1][1] = cosine;
    matrix->values[1][2] = sine;
    matrix->values[1][3] = 0.0f;
    matrix->values[2][0] = 0.0f;
    matrix->values[2][1] = -sine;
    matrix->values[2][2] = cosine;
    matrix->values[2][3] = 0.0f;
    matrix->values[3][0] = 0.0f;
    matrix->values[3][1] = 0.0f;
    matrix->values[3][2] = 0.0f;
    matrix->values[3][3] = 1.0f;
}
void MatrixRotateYF(MatrixF *matrix, float angle)
{
    float sine           = sinf(angle);
    float cosine         = cosf(angle);
    matrix->values[0][0] = cosine;
    matrix->values[0][1] = 0.0f;
    matrix->values[0][2] = sine;
    matrix->values[0][3] = 0.0f;
    matrix->values[1][0] = 0.0f;
    matrix->values[1][1] = 1.0f;
    matrix->values[1][2] = 0.0f;
    matrix->values[1][3] = 0.0f;
    matrix->values[2][0] = -sine;
    matrix->values[2][1] = 0.0f;
    matrix->values[2][2] = cosine;
    matrix->values[2][3] = 0.0f;
    matrix->values[3][0] = 0.0f;
    matrix->values[3][1] = 0.0f;
    matrix->values[3][2] = 0.0f;
    matrix->values[3][3] = 1.0f;
}
void MatrixRotateZF(MatrixF *matrix, float angle)
{
    float sine   = sinf(angle);
    float cosine = cosf(angle);

    matrix->values[0][0] = cosine;
    matrix->values[0][1] = -sine;
    matrix->values[0][2] = 0.0;
    matrix->values[0][3] = 0.0;
    matrix->values[1][0] = sine;
    matrix->values[1][1] = cosine;
    matrix->values[1][2] = 0;
    matrix->values[1][3] = 0;
    matrix->values[2][0] = 0.0;
    matrix->values[2][1] = 0.0;
    matrix->values[2][2] = 1.0;
    matrix->values[2][3] = 0.0;
    matrix->values[3][0] = 0.0;
    matrix->values[3][1] = 0.0;
    matrix->values[3][3] = 1.0;
    matrix->values[3][2] = 0.0;
}
void MatrixRotateXYZF(MatrixF *matrix, float angleX, float angleY, float angleZ)
{
    float sinX = sinf(angleX);
    float cosX = cosf(angleX);
    float sinY = sinf(angleY);
    float cosY = cosf(angleY);
    float sinZ = sinf(angleZ);
    float cosZ = cosf(angleZ);

    matrix->values[0][0] = (cosZ * cosY) + (sinZ * (sinY * sinX));
    matrix->values[0][1] = (sinZ * cosY) - (cosZ * (sinY * sinX));
    matrix->values[0][2] = sinY * cosX;
    matrix->values[0][3] = 0.0f;
    matrix->values[1][0] = sinZ * -cosX;
    matrix->values[1][1] = cosZ * cosX;
    matrix->values[1][2] = sinX;
    matrix->values[1][3] = 0.0f;
    matrix->values[2][0] = (sinZ * (cosY * sinX)) - (cosZ * sinY);
    matrix->values[2][1] = (sinZ * -sinY) - (cosZ * (cosY * sinX));
    matrix->values[2][2] = cosY * cosX;
    matrix->values[2][3] = 0.0f;
    matrix->values[3][0] = 0.0f;
    matrix->values[3][1] = 0.0f;
    matrix->values[3][2] = 0.0f;
    matrix->values[3][3] = 1.0f;
}

void MatrixInvertF(MatrixF *dstMatrix, MatrixF *matrix)
{
    double inv[16], det;
    double m[16];
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            m[(y << 2) + x] = matrix->values[y][x];
        }
    }

    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];

    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];

    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];

    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];

    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];

    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];

    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];

    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];

    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];

    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];

    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];

    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];

    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];

    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];

    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];

    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];

    det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];

    if (det == 0)
        return;

    det = 1.0 / det;

    for (int i = 0; i < 0x10; ++i) dstMatrix->values[i / 4][i % 4] = inv[i] * det;
}

// Render States
void ResetRenderStates()
{
    currentRenderState.renderMatrix = NULL;
    currentRenderState.vertPtr      = drawVertexList;
    currentRenderState.indexCount   = 0;
    currentRenderState.id           = 0;
    currentRenderState.blendMode    = 0;
    currentRenderState.useColors    = false;
    currentRenderState.useTexture   = false;
    currentRenderState.depthTest    = false;
    currentRenderState.useNormals   = false;
    currentRenderState.useFilter    = false;
    currentRenderState.indexPtr     = drawIndexList;
    renderStateCount                = -1;
    vertexListSize                  = 0;
    vertexR                         = 0xFF;
    vertexG                         = 0xFF;
    vertexB                         = 0xFF;
}
void SetRenderBlendMode(byte mode)
{
    if (currentRenderState.blendMode != mode && currentRenderState.indexCount) {
        RenderState *state = &renderStateList[renderStateCount++];
        memcpy(state, &currentRenderState, sizeof(RenderState));

        currentRenderState.indexCount = 0;
        currentRenderState.id         = 0;
        currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
    }
    currentRenderState.blendMode = mode;
}
void SetRenderVertexColor(byte r, byte g, byte b)
{
    vertexR = r;
    vertexG = g;
    vertexB = b;
}

#undef near
#undef far

#if RETRO_USING_OPENGL
static GLuint glProgScene     = 0;
static GLuint glProgLanczos   = 0;
static float glProjMatrix[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };

static GLint locSceneMVP       = -1;
static GLint locSceneUseTex    = -1;
static GLint locSceneUseColor  = -1;
static GLint locSceneUseNormal = -1;
static GLint locSceneTex       = -1;
static GLint attrScenePos      = -1;
static GLint attrSceneNormal   = -1;
static GLint attrSceneUV       = -1;
static GLint attrSceneColor    = -1;

static GLint locLanczosMVP     = -1;
static GLint locLanczosTex     = -1;
static GLint locLanczosSrcSize = -1;
static GLint locLanczosOutSize = -1;
static GLint locLanczosScreenY = -1;
static GLint attrLanczosPos    = -1;
static GLint attrLanczosUV     = -1;
static GLint attrLanczosColor  = -1;

static GLuint CompileGLShader(GLenum type, const char *src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(s, sizeof(log), NULL, log);
        PrintLog("GL Shader Compile Error: %s", log);
    }
    return s;
}

static void InitGLShaders()
{
    if (glProgScene != 0)
        return;

    const char *sceneVS =
        "#version 100\n"
        "attribute vec3 a_pos;\n"
        "attribute vec3 a_normal;\n"
        "attribute vec2 a_uv;\n"
        "attribute vec4 a_color;\n"
        "uniform mat4 u_mvp;\n"
        "uniform int u_useNormal;\n"
        "varying vec2 v_uv;\n"
        "varying vec4 v_color;\n"
        "void main() {\n"
        "    gl_Position = u_mvp * vec4(a_pos, 1.0);\n"
        "    v_uv = a_uv;\n"
        "    if (u_useNormal == 1) {\n"
        "        float diff = max(dot(normalize(a_normal), vec3(0.0, 0.0, 1.0)), 0.0);\n"
        "        vec3 lit = clamp(vec3(2.0) + vec3(diff), 0.0, 1.0);\n"
        "        v_color = vec4(lit, 1.0);\n"
        "    } else {\n"
        "        v_color = a_color;\n"
        "    }\n"
        "}\n";

    const char *sceneFS =
        "#version 100\n"
        "precision mediump float;\n"
        "varying vec2 v_uv;\n"
        "varying vec4 v_color;\n"
        "uniform sampler2D u_tex;\n"
        "uniform int u_useTex;\n"
        "uniform int u_useColor;\n"
        "void main() {\n"
        "    vec4 col = (u_useColor == 1) ? v_color : vec4(1.0);\n"
        "    if (u_useTex == 1)\n"
        "        col *= texture2D(u_tex, v_uv);\n"
        "    gl_FragColor = col;\n"
        "}\n";

    GLuint vs = CompileGLShader(GL_VERTEX_SHADER, sceneVS);
    GLuint fs = CompileGLShader(GL_FRAGMENT_SHADER, sceneFS);
    glProgScene = glCreateProgram();
    glAttachShader(glProgScene, vs);
    glAttachShader(glProgScene, fs);
    glLinkProgram(glProgScene);
    glDeleteShader(vs);
    glDeleteShader(fs);

    locSceneMVP       = glGetUniformLocation(glProgScene, "u_mvp");
    locSceneUseTex    = glGetUniformLocation(glProgScene, "u_useTex");
    locSceneUseColor  = glGetUniformLocation(glProgScene, "u_useColor");
    locSceneUseNormal = glGetUniformLocation(glProgScene, "u_useNormal");
    locSceneTex       = glGetUniformLocation(glProgScene, "u_tex");
    attrScenePos      = glGetAttribLocation(glProgScene, "a_pos");
    attrSceneNormal   = glGetAttribLocation(glProgScene, "a_normal");
    attrSceneUV       = glGetAttribLocation(glProgScene, "a_uv");
    attrSceneColor    = glGetAttribLocation(glProgScene, "a_color");

    const char *lanczosVS =
        "#version 100\n"
        "attribute vec3 a_pos;\n"
        "attribute vec2 a_uv;\n"
        "attribute vec4 a_color;\n"
        "uniform mat4 u_mvp;\n"
        "varying vec2 v_uv;\n"
        "varying vec4 v_color;\n"
        "void main() {\n"
        "    gl_Position = u_mvp * vec4(a_pos, 1.0);\n"
        "    v_uv = a_uv;\n"
        "    v_color = a_color;\n"
        "}\n";

    const char *lanczosFS =
        "#version 100\n"
        "precision highp float;\n"
        "varying vec2 v_uv;\n"
        "varying vec4 v_color;\n"
        "uniform sampler2D u_tex;\n"
        "uniform vec2 u_sourceSize;\n"
        "uniform vec2 u_outputSize;\n"
        "uniform float u_screenY;\n"
        "vec4 lanczos2_fast(vec4 x) {\n"
        "    x = min(abs(x), 2.0);\n"
        "    vec4 x2 = x * x;\n"
        "    vec4 w1 = (1.1667 * x - 2.1667) * x2 + 1.0;\n"
        "    vec4 w2 = ((-0.3889 * x + 1.9444) * x - 3.1111) * x + 1.5556;\n"
        "    return mix(w1, w2, step(1.0, x));\n"
        "}\n"
        "void main() {\n"
        "    float prescale = max(1.0, floor(u_outputSize.y / u_screenY));\n"
        "    vec2 virtual_size = u_sourceSize * prescale;\n"
        "    vec2 v_texel = v_uv * virtual_size - 0.5;\n"
        "    vec2 v_base = floor(v_texel);\n"
        "    vec2 d = v_texel - v_base;\n"
        "    vec4 wx = lanczos2_fast(vec4(-1.0, 0.0, 1.0, 2.0) - d.x);\n"
        "    vec4 wy = lanczos2_fast(vec4(-1.0, 0.0, 1.0, 2.0) - d.y);\n"
        "    vec4 sx = floor((v_base.x + vec4(-0.5, 0.5, 1.5, 2.5)) / prescale);\n"
        "    vec4 sy = floor((v_base.y + vec4(-0.5, 0.5, 1.5, 2.5)) / prescale);\n"
        "    vec4 eqX = 1.0 - abs(sign(sx - sx.x));\n"
        "    vec4 eqY = 1.0 - abs(sign(sy - sy.x));\n"
        "    float wx0 = dot(wx, eqX);\n"
        "    float wx1 = dot(wx, 1.0 - eqX);\n"
        "    float wy0 = dot(wy, eqY);\n"
        "    float wy1 = dot(wy, 1.0 - eqY);\n"
        "    float fx = wx1 / (wx0 + wx1);\n"
        "    float fy = wy1 / (wy0 + wy1);\n"
        "    vec2 final_uv = (vec2(sx.x + fx, sy.x + fy) + 0.5) / u_sourceSize;\n"
        "    gl_FragColor = texture2D(u_tex, final_uv) * v_color;\n"
        "}\n";

    GLuint lvs = CompileGLShader(GL_VERTEX_SHADER, lanczosVS);
    GLuint lfs = CompileGLShader(GL_FRAGMENT_SHADER, lanczosFS);
    glProgLanczos = glCreateProgram();
    glAttachShader(glProgLanczos, lvs);
    glAttachShader(glProgLanczos, lfs);
    glLinkProgram(glProgLanczos);
    glDeleteShader(lvs);
    glDeleteShader(lfs);

    locLanczosMVP     = glGetUniformLocation(glProgLanczos, "u_mvp");
    locLanczosTex     = glGetUniformLocation(glProgLanczos, "u_tex");
    locLanczosSrcSize = glGetUniformLocation(glProgLanczos, "u_sourceSize");
    locLanczosOutSize = glGetUniformLocation(glProgLanczos, "u_outputSize");
    locLanczosScreenY = glGetUniformLocation(glProgLanczos, "u_screenY");
    attrLanczosPos    = glGetAttribLocation(glProgLanczos, "a_pos");
    attrLanczosUV     = glGetAttribLocation(glProgLanczos, "a_uv");
    attrLanczosColor  = glGetAttribLocation(glProgLanczos, "a_color");
}
#endif

void SetPerspectiveMatrix(float w, float h, float near, float far)
{
    float val = tanf((float)(0.017453292f * w) * 0.5f);
#if RETRO_USING_OPENGL
    float aspectScale = 320.0f / (SCREEN_YSIZE * ((float)displaySettings.width / (float)displaySettings.height));
    memset(glProjMatrix, 0, sizeof(glProjMatrix));
    glProjMatrix[0]  = (1.0f / val) * aspectScale;
    glProjMatrix[5]  = 1.0f / (val * h);
    glProjMatrix[10] = (far + near) / (far - near);
    glProjMatrix[11] = 1.0f;
    glProjMatrix[14] = -((far + far) * near) / (far - near);
#endif
}

void SetupDrawIndexList()
{
    int index = 0;
    for (int i = 0; i < DRAWINDEX_COUNT;) {
        drawIndexList[i + 2] = index + 0;
        drawIndexList[i + 1] = index + 1;
        drawIndexList[i + 0] = index + 2;
        drawIndexList[i + 5] = index + 1;
        drawIndexList[i + 4] = index + 3;
        drawIndexList[i + 3] = index + 2;
        index += 4;
        i += 6;
    }
}

void SetRenderMatrix(MatrixF *matrix) { currentRenderState.renderMatrix = matrix; }

void NewRenderState()
{
    if (renderStateCount < RENDERSTATE_COUNT) {
        if (currentRenderState.indexCount) {
            RenderState *state = &renderStateList[renderStateCount];
            memcpy(state, &currentRenderState, sizeof(RenderState));

            currentRenderState.id         = 0;
            currentRenderState.indexCount = 0;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }
    }
}

void RenderScene()
{
#if RETRO_USING_OPENGL
    InitGLShaders();
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
#endif
    if (renderStateCount == -1)
        return;

#if !RETRO_USE_ORIGINAL_CODE
    float dimAmount = 1.0;
    if ((!Engine.masterPaused || Engine.frameStep) && !drawStageGFXHQ) {
        if (Engine.dimTimer < Engine.dimLimit) {
            if (Engine.dimPercent < 1.0) {
                Engine.dimPercent += 0.05;
                if (Engine.dimPercent > 1.0)
                    Engine.dimPercent = 1.0;
            }
        }
        else if (Engine.dimPercent > 0.25 && Engine.dimLimit >= 0) {
            Engine.dimPercent *= 0.9;
        }

        dimAmount = Engine.dimMax * Engine.dimPercent;
    }

    if (dimAmount < 1.0) {
        SetRenderBlendMode(RENDER_BLEND_ALPHA);
        RenderRect(-SCREEN_CENTERX_F, SCREEN_CENTERY_F, 160.0, SCREEN_XSIZE_F, SCREEN_YSIZE_F, 0, 0, 0, 0xFF - (dimAmount * 0xFF));
        SetRenderBlendMode(RENDER_BLEND_NONE);
    }
#endif

    if (currentRenderState.indexCount) {
        RenderState *state = &renderStateList[renderStateCount];
        memcpy(state, &currentRenderState, sizeof(RenderState));

        currentRenderState.indexCount = 0;
        currentRenderState.id         = 0;
        currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
        renderStateCount++;
    }

    uint prevTexID     = 0;
    bool prevDepth     = false;
    byte prevBlendMode = 0;

    for (int i = 0; i < renderStateCount; ++i) {
        RenderState *state = &renderStateList[i];

#if RETRO_USING_OPENGL
        MatrixF mvp;
        memcpy(&mvp, glProjMatrix, sizeof(MatrixF));
if (state->renderMatrix) {
MatrixF model;
memcpy(&model, state->renderMatrix, sizeof(MatrixF));
MatrixMultiplyF(&model, &mvp);
memcpy(&mvp, &model, sizeof(MatrixF));
}
if (state->depthTest != prevDepth) {
if (state->depthTest)
glEnable(GL_DEPTH_TEST);
else
glDisable(GL_DEPTH_TEST);
prevDepth = state->depthTest;
}
if (state->blendMode != prevBlendMode) {
if (state->blendMode == 0) {
glDisable(GL_BLEND);
}
else {
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
glEnable(GL_BLEND);
}
prevBlendMode = state->blendMode;
}
if (state->useFilter) {
glUseProgram(glProgLanczos);
glUniformMatrix4fv(locLanczosMVP, 1, GL_FALSE, (const GLfloat *)&mvp);
glUniform1i(locLanczosTex, 0);
glUniform2f(locLanczosSrcSize, (float)textureList[0].width, (float)textureList[0].height);
glUniform2f(locLanczosOutSize, (float)displaySettings.width, (float)displaySettings.height);
glUniform1f(locLanczosScreenY, (float)SCREEN_YSIZE);
glActiveTexture(GL_TEXTURE0);
glBindTexture(GL_TEXTURE_2D, state->id);
glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
prevTexID = state->id;
glEnableVertexAttribArray(attrLanczosPos);
glVertexAttribPointer(attrLanczosPos, 3, GL_FLOAT, GL_FALSE, sizeof(DrawVertex), &state->vertPtr->vertX);
glEnableVertexAttribArray(attrLanczosUV);
glVertexAttribPointer(attrLanczosUV, 2, GL_FLOAT, GL_FALSE, sizeof(DrawVertex), &state->vertPtr->texCoordX);
glEnableVertexAttribArray(attrLanczosColor);
glVertexAttribPointer(attrLanczosColor, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(DrawVertex), &state->vertPtr->r);
glDrawElements(GL_TRIANGLES, state->indexCount, GL_UNSIGNED_SHORT, state->indexPtr);
glDisableVertexAttribArray(attrLanczosPos);
glDisableVertexAttribArray(attrLanczosUV);
glDisableVertexAttribArray(attrLanczosColor);
}
else {
glUseProgram(glProgScene);
glUniformMatrix4fv(locSceneMVP, 1, GL_FALSE, (const GLfloat *)&mvp);
glUniform1i(locSceneUseTex, state->useTexture ? 1 : 0);
glUniform1i(locSceneUseColor, state->useColors ? 1 : 0);
glUniform1i(locSceneUseNormal, state->useNormals ? 1 : 0);
glUniform1i(locSceneTex, 0);
if (state->useTexture && state->id != prevTexID) {
glActiveTexture(GL_TEXTURE0);
glBindTexture(GL_TEXTURE_2D, state->id);
prevTexID = state->id;
}
glEnableVertexAttribArray(attrScenePos);
glVertexAttribPointer(attrScenePos, 3, GL_FLOAT, GL_FALSE, sizeof(DrawVertex), &state->vertPtr->vertX);
if (state->useTexture) {
glEnableVertexAttribArray(attrSceneUV);
glVertexAttribPointer(attrSceneUV, 2, GL_FLOAT, GL_FALSE, sizeof(DrawVertex), &state->vertPtr->texCoordX);
}
if (state->useColors) {
glEnableVertexAttribArray(attrSceneColor);
glVertexAttribPointer(attrSceneColor, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(DrawVertex), &state->vertPtr->r);
}
if (state->useNormals) {
glEnableVertexAttribArray(attrSceneNormal);
glVertexAttribPointer(attrSceneNormal, 3, GL_FLOAT, GL_FALSE, sizeof(DrawVertex), &state->vertPtr->normalX);
}
glDrawElements(GL_TRIANGLES, state->indexCount, GL_UNSIGNED_SHORT, state->indexPtr);
glDisableVertexAttribArray(attrScenePos);
if (state->useTexture)
glDisableVertexAttribArray(attrSceneUV);
if (state->useColors)
glDisableVertexAttribArray(attrSceneColor);
if (state->useNormals)
glDisableVertexAttribArray(attrSceneNormal);
}
#endif
}
}

int stb_read_cb(void *user, char *data, int size)
{
    FileRead(data, size);
    return size;
}
void stb_skip_cb(void *user, int n) { FileSkip(n); }
int stb_eof_cb(void *user) { return ReachedEndOfFile(); }

// Textures
int LoadTexture(const char *filePath, int format)
{
    int texID = 0;
    for (int i = 0; i < TEXTURE_COUNT; ++i) {
        if (StrComp(textureList[texID].fileName, filePath))
            return texID;
        if (!StrLength(textureList[texID].fileName))
            break;
        texID++;
    }
    if (texID == TEXTURE_COUNT)
        return 0;

    FileInfo info;
    if (LoadFile(filePath, &info)) {

        stbi_io_callbacks callbacks;
        callbacks.read = stb_read_cb;
        callbacks.skip = stb_skip_cb;
        callbacks.eof  = stb_eof_cb;

        int width     = 0;
        int height    = 0;
        int channels  = 0;
        stbi_uc *data = stbi_load_from_callbacks(&callbacks, NULL, &width, &height, &channels, 4);

        if (width > 0 && height > 0) {
            TextureInfo *texture = &textureList[texID];
            texture->width       = width;
            texture->height      = height;
            texture->format      = format;
            StrCopy(texture->fileName, filePath);

            float normalize = 0;
            if (FindStringToken(fileName, "@2", 1) > 0)
                normalize = 2.0;
            else if (FindStringToken(fileName, "@1", 1) > 0)
                normalize = 0.5;
            else
                normalize = 1.0;
            texture->widthN  = normalize / width;
            texture->heightN = normalize / height;

#if RETRO_USING_OPENGL
            glGenTextures(1, &texture->id);
            glBindTexture(GL_TEXTURE_2D, texture->id);
#endif

            int id = 0;
            switch (format) {
                default: break;
                case TEXFMT_RGBA4444: {
                    ushort *pixels = (ushort *)malloc(width * height * sizeof(ushort));

                    for (int y = 0; y < height; ++y) {
                        for (int x = 0; x < width; ++x) {
                            int r                   = (data[id++] >> 4) << 12;
                            int g                   = (data[id++] >> 4) << 8;
                            int b                   = (data[id++]) & 0xF0;
                            int a                   = (data[id++] >> 4);
                            pixels[x + (y * width)] = a | r | g | b;
                        }
                    }

#if RETRO_USING_OPENGL
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture->width, texture->height, 0, GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, pixels);
                    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glBindTexture(GL_TEXTURE_2D, 0);
#endif

                    free(pixels);
                    break;
                }
                case TEXFMT_RGBA5551: {
                    ushort *pixels = (ushort *)malloc(width * height * sizeof(ushort));

                    for (int y = 0; y < height; ++y) {
                        for (int x = 0; x < width; ++x) {
                            int r                   = data[id++];
                            int g                   = data[id++];
                            int b                   = data[id++];
                            int a                   = data[id++];
                            pixels[x + (y * width)] = RGB888_TO_RGB5551(r, g, b) | (a ? 1 : 0);
                        }
                    }

#if RETRO_USING_OPENGL
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture->width, texture->height, 0, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, pixels);
                    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glBindTexture(GL_TEXTURE_2D, 0);
#endif

                    free(pixels);
                    break;
                }
                case TEXFMT_RGBA8888: {
                    uint *pixels = (uint *)malloc(width * height * sizeof(uint));

                    for (int y = 0; y < height; ++y) {
                        for (int x = 0; x < width; ++x) {
                            int r                   = data[id++];
                            int g                   = data[id++];
                            int b                   = data[id++];
                            int a                   = data[id++];
                            pixels[x + (y * width)] = (a << 24) | (b << 16) | (g << 8) | (r << 0);
                        }
                    }

#if RETRO_USING_OPENGL
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture->width, texture->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
                    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glBindTexture(GL_TEXTURE_2D, 0);
#endif

                    free(pixels);
                    break;
                }
            }
        }

        CloseFile();
        stbi_image_free(data);

        return texID;
    }
    return 0;
}
void ReplaceTexture(const char *filePath, int texID)
{
    FileInfo info;
    if (LoadFile(filePath, &info)) {

        stbi_io_callbacks callbacks;
        callbacks.read = stb_read_cb;
        callbacks.skip = stb_skip_cb;
        callbacks.eof  = stb_eof_cb;

        int width     = 0;
        int height    = 0;
        int channels  = 0;
        stbi_uc *data = stbi_load_from_callbacks(&callbacks, NULL, &width, &height, &channels, 4);

        if (width > 0 && height > 0) {
            TextureInfo *texture = &textureList[texID];
            StrCopy(texture->fileName, filePath);

            float normalize = 0;
            if (FindStringToken(fileName, "@2", 1) > 0)
                normalize = 2.0;
            else if (FindStringToken(fileName, "@1", 1) > 0)
                normalize = 0.5;
            else
                normalize = 1.0;
            texture->widthN  = normalize / width;
            texture->heightN = normalize / height;

#if RETRO_USING_OPENGL
            glBindTexture(GL_TEXTURE_2D, texture->id);
#endif

            int id = 0;
            switch (texture->format) {
                default: break;
                case TEXFMT_RGBA4444: {
                    ushort *pixels = (ushort *)malloc(width * height * sizeof(ushort));

                    for (int y = 0; y < height; ++y) {
                        for (int x = 0; x < width; ++x) {
                            int r                   = (data[id++] >> 4) << 12;
                            int g                   = (data[id++] >> 4) << 8;
                            int b                   = (data[id++]) & 0xF0;
                            int a                   = (data[id++] >> 4);
                            pixels[x + (y * width)] = a | r | g | b;
                        }
                    }

#if RETRO_USING_OPENGL
                    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, texture->width, texture->height, GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, pixels);
                    glBindTexture(GL_TEXTURE_2D, 0);
#endif

                    free(pixels);
                    break;
                }
                case TEXFMT_RGBA5551: {
                    ushort *pixels = (ushort *)malloc(width * height * sizeof(ushort));

                    for (int y = 0; y < height; ++y) {
                        for (int x = 0; x < width; ++x) {
                            int r                   = data[id++];
                            int g                   = data[id++];
                            int b                   = data[id++];
                            int a                   = data[id++];
                            pixels[x + (y * width)] = RGB888_TO_RGB5551(r, g, b) | (a ? 1 : 0);
                        }
                    }
#if RETRO_USING_OPENGL
                    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, texture->width, texture->height, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, pixels);
                    glBindTexture(GL_TEXTURE_2D, 0);
#endif

                    free(pixels);
                    break;
                }
                case TEXFMT_RGBA8888: {
                    uint *pixels = (uint *)malloc(width * height * sizeof(uint));

                    for (int y = 0; y < height; ++y) {
                        for (int x = 0; x < width; ++x) {
                            int r                   = data[id++];
                            int g                   = data[id++];
                            int b                   = data[id++];
                            int a                   = data[id++];
                            pixels[x + (y * width)] = (a << 24) | (b << 16) | (g << 8) | (r << 0);
                        }
                    }

#if RETRO_USING_OPENGL
                    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, texture->width, texture->height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
                    glBindTexture(GL_TEXTURE_2D, 0);
#endif

                    free(pixels);
                    break;
                }
            }
        }

        CloseFile();
        stbi_image_free(data);
    }
}
void ClearTextures(bool keepBuffer)
{
    for (int i = (keepBuffer ? 1 : 0); i < TEXTURE_COUNT; ++i) {
#if RETRO_USING_OPENGL
        glDeleteTextures(1, &textureList[i].id);
#endif
        StrCopy(textureList[i].fileName, "");
    }
}

// Meshes
MeshInfo *LoadMesh(const char *filePath, byte textureID)
{
    int meshID = 0;
    for (int i = 0; i < MESH_COUNT; ++i) {
        if (StrComp(meshList[meshID].fileName, filePath) && meshList[meshID].textureID == textureID)
            return &meshList[meshID];
        if (!StrLength(meshList[meshID].fileName))
            break;
        meshID++;
    }
    if (meshID == MESH_COUNT)
        return 0;

    FileInfo info;
    if (LoadFile(filePath, &info)) {
        byte buffer[4];
        FileRead(buffer, 4 * sizeof(byte));
        if (buffer[0] == 'R' && buffer[1] == '3' && buffer[2] == 'D' && buffer[3] == '\0') {
            MeshInfo *mesh = &meshList[meshID];

            StrCopy(mesh->fileName, filePath);
            mesh->textureID = textureID;

            FileRead(buffer, sizeof(ushort));
            mesh->vertexCount = buffer[0] + (buffer[1] << 8);
            mesh->vertices    = (DrawVertex *)malloc(sizeof(DrawVertex) * mesh->vertexCount);

            for (int v = 0; v < mesh->vertexCount; ++v) {
                float buf = 0;
                FileRead(&buf, sizeof(float));
                mesh->vertices[v].texCoordX = buf;

                FileRead(&buf, sizeof(float));
                mesh->vertices[v].texCoordY = buf;

                mesh->vertices[v].r = 0xFF;
                mesh->vertices[v].g = 0xFF;
                mesh->vertices[v].b = 0xFF;
                mesh->vertices[v].a = 0xFF;
            }

            FileRead(buffer, sizeof(ushort));
            mesh->indexCount = buffer[0] + (buffer[1] << 8);
            mesh->indices    = (ushort *)malloc(sizeof(ushort) * (3 * mesh->indexCount));

            int id = 0;
            for (int i = 0; i < mesh->indexCount; ++i) {
                FileRead(buffer, sizeof(ushort));
                mesh->indices[id + 2] = buffer[0] + (buffer[1] << 8);

                FileRead(buffer, sizeof(ushort));
                mesh->indices[id + 1] = buffer[0] + (buffer[1] << 8);

                FileRead(buffer, sizeof(ushort));
                mesh->indices[id + 0] = buffer[0] + (buffer[1] << 8);

                id += 3;
            }

            FileRead(buffer, sizeof(ushort));
            mesh->frameCount = buffer[0] + (buffer[1] << 8);

            if (mesh->frameCount <= 1) {
                for (int v = 0; v < mesh->vertexCount; ++v) {
                    float buf = 0;
                    FileRead(&buf, sizeof(float));
                    mesh->vertices[v].vertX = buf;

                    FileRead(&buf, sizeof(float));
                    mesh->vertices[v].vertY = buf;

                    FileRead(&buf, sizeof(float));
                    mesh->vertices[v].vertZ = buf;

                    FileRead(&buf, sizeof(float));
                    mesh->vertices[v].normalX = buf;

                    FileRead(&buf, sizeof(float));
                    mesh->vertices[v].normalY = buf;

                    FileRead(&buf, sizeof(float));
                    mesh->vertices[v].normalZ = buf;
                }
            }
            else {
                mesh->frames = (MeshVertex *)malloc(mesh->frameCount * mesh->vertexCount * sizeof(MeshVertex));
                for (int f = 0; f < mesh->frameCount; ++f) {
                    int frameOff = (f * mesh->vertexCount);
                    for (int v = 0; v < mesh->vertexCount; ++v) {
                        float buf = 0;
                        FileRead(&buf, sizeof(float));
                        mesh->frames[frameOff + v].vertX = buf;

                        FileRead(&buf, sizeof(float));
                        mesh->frames[frameOff + v].vertY = buf;

                        FileRead(&buf, sizeof(float));
                        mesh->frames[frameOff + v].vertZ = buf;

                        FileRead(&buf, sizeof(float));
                        mesh->frames[frameOff + v].normalX = buf;

                        FileRead(&buf, sizeof(float));
                        mesh->frames[frameOff + v].normalY = buf;

                        FileRead(&buf, sizeof(float));
                        mesh->frames[frameOff + v].normalZ = buf;
                    }
                }
            }
            CloseFile();

            return mesh;
        }
        else {
            CloseFile();
        }
    }
    return NULL;
}
void ClearMeshData()
{
    for (int i = 0; i < MESH_COUNT; ++i) {
        MeshInfo *mesh = &meshList[i];
        if (StrLength(mesh->fileName)) {
            if (mesh->frameCount > 1)
                free(mesh->frames);
            if (mesh->indexCount)
                free(mesh->indices);
            if (mesh->vertexCount)
                free(mesh->vertices);

            mesh->frameCount  = 0;
            mesh->indexCount  = 0;
            mesh->vertexCount = 0;

            StrCopy(meshList[i].fileName, "");
        }
    }
}
void SetMeshAnimation(MeshInfo *mesh, MeshAnimator *animator, ushort frameID, ushort frameCount, float speed)
{
    animator->frameCount = frameCount;
    if (frameCount >= mesh->frameCount)
        animator->frameCount = mesh->frameCount - 1;
    if (frameID < mesh->frameCount) {
        animator->loopIndex = frameID;
        animator->frameID   = frameID;
    }
    else {
        animator->loopIndex = 0;
        animator->frameID   = 0;
    }
    animator->animationSpeed = speed;
}
void AnimateMesh(MeshInfo *mesh, MeshAnimator *animator)
{
    if (mesh->frameCount > 1) {
        if (!animator->animationFinished) {
            animator->animationTimer += animator->animationSpeed;

            while (animator->animationTimer > 1.0f) { // new frame (forwards)
                animator->animationTimer -= 1.0f;
                animator->frameID++;

                if (animator->loopAnimation) {
                    if (animator->frameID >= animator->frameCount)
                        animator->frameID = animator->loopIndex;
                }
                else if (animator->frameID >= animator->frameCount) {
                    animator->frameID           = animator->frameCount;
                    animator->animationFinished = true;
                    animator->animationTimer    = 0.0f;
                }
            }
            while (animator->animationTimer < 0.0f) { // new frame (backwards)
                animator->animationTimer += 1.0f;
                animator->frameID--;

                if (animator->frameID < animator->loopIndex || animator->frameID >= animator->frameCount) {
                    if (animator->loopAnimation) {
                        animator->frameID = animator->frameCount;
                    }
                    else {
                        animator->frameID           = animator->loopIndex;
                        animator->animationTimer    = 0.0f;
                        animator->animationFinished = true;
                    }
                }
            }

            ushort frameID   = animator->frameID;
            ushort nextFrame = animator->frameID + 1;
            if (nextFrame >= animator->frameCount && animator->animationSpeed >= 0)
                nextFrame = animator->loopIndex;
            if (frameID >= animator->frameCount && animator->animationSpeed < 0)
                frameID = animator->loopIndex;

            float interp2 = animator->animationTimer;
            float interp  = 1.0 - animator->animationTimer;

            MeshVertex *vert     = &mesh->frames[frameID * mesh->vertexCount];
            MeshVertex *nextVert = &mesh->frames[nextFrame * mesh->vertexCount];
            for (int v = 0; v < mesh->vertexCount; ++v) {
                mesh->vertices[v].vertX   = (vert->vertX * interp) + (nextVert->vertX * interp2);
                mesh->vertices[v].vertY   = (vert->vertY * interp) + (nextVert->vertY * interp2);
                mesh->vertices[v].vertZ   = (vert->vertZ * interp) + (nextVert->vertZ * interp2);
                mesh->vertices[v].normalX = (vert->normalX * interp) + (nextVert->normalX * interp2);
                mesh->vertices[v].normalY = (vert->normalY * interp) + (nextVert->normalY * interp2);
                mesh->vertices[v].normalZ = (vert->normalZ * interp) + (nextVert->normalZ * interp2);

                vert++;
                nextVert++;
            }
        }
        else if (animator->loopAnimation)
            animator->animationFinished = false;
    }
}

void SetMeshVertexColors(MeshInfo *mesh, byte r, byte g, byte b, byte a)
{
    for (int v = 0; v < mesh->vertexCount; ++v) {
        mesh->vertices[v].r = r;
        mesh->vertices[v].g = g;
        mesh->vertices[v].b = b;
        mesh->vertices[v].a = a;
    }
}

// Rendering
void TransferRetroBuffer()
{
#if RETRO_USING_OPENGL
    glBindTexture(GL_TEXTURE_2D, textureList[0].id);
    if (convertTo32Bit) {
        ushort *frameBufferPtr = Engine.frameBuffer;
        uint *texBufferPtr     = Engine.texBuffer;
        for (int y = 0; y < SCREEN_YSIZE; ++y) {
            for (int x = 0; x < GFX_LINESIZE; ++x) {
                texBufferPtr[x] = gfxPalette16to32[frameBufferPtr[x]];
            }
            texBufferPtr += GFX_LINESIZE;
            frameBufferPtr += GFX_LINESIZE;
        }

        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, GFX_LINESIZE, SCREEN_YSIZE, GL_RGBA, GL_UNSIGNED_BYTE, Engine.texBuffer);
    }
    else {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, GFX_LINESIZE, SCREEN_YSIZE, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, Engine.frameBuffer);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
#endif
}
void RenderRetroBuffer(int alpha, float z)
{
    if (vertexListSize < DRAWVERTEX_COUNT && textureList[0].format) {
        if (renderStateCount < 0 || currentRenderState.id != textureList[0].id) {
            if (renderStateCount >= 0) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));
            }
            currentRenderState.indexCount = 0;
            currentRenderState.id         = textureList[0].id;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = true;
            currentRenderState.useFilter  = true;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            DrawVertex *vertex1 = &drawVertexList[vertexListSize];
            vertex1->vertX      = retroVertexList[0];
            vertex1->vertY      = retroVertexList[1];
            vertex1->vertZ      = z;
            vertex1->texCoordX  = retroVertexList[6];
            vertex1->texCoordY  = retroVertexList[7];
            vertex1->r          = vertexR;
            vertex1->g          = vertexG;
            vertex1->b          = vertexB;
            vertex1->a          = a;

            DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
            vertex2->vertX      = retroVertexList[9];
            vertex2->vertY      = retroVertexList[10];
            vertex2->vertZ      = z;
            vertex2->texCoordX  = retroVertexList[15];
            vertex2->texCoordY  = retroVertexList[16];
            vertex2->r          = vertexR;
            vertex2->g          = vertexG;
            vertex2->b          = vertexB;
            vertex2->a          = a;

            DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
            vertex3->vertX      = retroVertexList[18];
            vertex3->vertY      = retroVertexList[19];
            vertex3->vertZ      = z;
            vertex3->texCoordX  = retroVertexList[24];
            vertex3->texCoordY  = retroVertexList[25];
            vertex3->r          = vertexR;
            vertex3->b          = vertexB;
            vertex3->g          = vertexG;
            vertex3->a          = a;

            DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
            vertex4->vertX      = retroVertexList[27];
            vertex4->vertY      = retroVertexList[28];
            vertex4->vertZ      = z;
            vertex4->texCoordX  = retroVertexList[33];
            vertex4->texCoordY  = retroVertexList[34];
            vertex4->r          = vertexR;
            vertex4->g          = vertexG;
            vertex4->b          = vertexB;
            vertex4->a          = a;

            currentRenderState.indexCount += 6;
            vertexListSize += 4;
        }
    }
}

void RenderImage(float x, float y, float z, float scaleX, float scaleY, float pivotX, float pivotY, float sprW, float sprH, float sprX, float sprY,
                 int alpha, byte texture)
{
    if (vertexListSize < DRAWVERTEX_COUNT && textureList[texture].format) {
        if (renderStateCount < 0) {
            currentRenderState.indexCount = 0;
            currentRenderState.id         = textureList[texture].id;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = true;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }
        else {
            bool flag = false;
            if (currentRenderState.useTexture)
                flag = currentRenderState.id == textureList[texture].id;

            if (!flag) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));

                currentRenderState.indexCount = 0;
                currentRenderState.id         = textureList[texture].id;
                currentRenderState.useColors  = true;
                currentRenderState.useTexture = true;
                currentRenderState.useFilter  = false;
                currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
                currentRenderState.indexPtr   = drawIndexList;
                renderStateCount++;
            }
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            DrawVertex *vertex1 = &drawVertexList[vertexListSize];
            vertex1->vertX      = x - (pivotX * scaleX);
            vertex1->vertY      = (pivotY * scaleY) + y;
            vertex1->vertZ      = z;
            vertex1->texCoordX  = sprX * textureList[texture].widthN;
            vertex1->texCoordY  = sprY * textureList[texture].heightN;
            vertex1->r          = vertexR;
            vertex1->g          = vertexG;
            vertex1->b          = vertexB;
            vertex1->a          = a;

            DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
            vertex2->vertX      = ((sprW - pivotX) * scaleX) + x;
            vertex2->vertY      = vertex1->vertY;
            vertex2->vertZ      = z;
            vertex2->texCoordX  = (sprX + sprW) * textureList[texture].widthN;
            vertex2->texCoordY  = vertex1->texCoordY;
            vertex2->r          = vertexR;
            vertex2->g          = vertexG;
            vertex2->b          = vertexB;
            vertex2->a          = a;

            DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
            vertex3->vertX      = vertex1->vertX;
            vertex3->vertY      = y - ((sprH - pivotY) * scaleY);
            vertex3->vertZ      = z;
            vertex3->texCoordX  = vertex1->texCoordX;
            vertex3->texCoordY  = (sprY + sprH) * textureList[texture].heightN;
            vertex3->r          = vertexR;
            vertex3->g          = vertexG;
            vertex3->b          = vertexB;
            vertex3->a          = a;

            DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
            vertex4->vertX      = vertex2->vertX;
            vertex4->vertY      = vertex3->vertY;
            vertex4->vertZ      = z;
            vertex4->texCoordX  = vertex2->texCoordX;
            vertex4->texCoordY  = vertex3->texCoordY;
            vertex4->r          = vertexR;
            vertex4->g          = vertexG;
            vertex4->b          = vertexB;
            vertex4->a          = a;
            vertexListSize += 4;
            currentRenderState.indexCount += 6;
        }
    }
}
void RenderImageClipped(float x, float y, float z, float scaleX, float scaleY, float pivotX, float pivotY, float sprW, float sprH, float sprX,
                        float sprY, int alpha, byte texture)
{
    if (vertexListSize < DRAWVERTEX_COUNT && textureList[texture].format) {
        if (renderStateCount < 0) {
            currentRenderState.indexCount = 0;
            currentRenderState.id         = textureList[texture].id;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = true;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }
        else {
            bool flag = false;
            if (currentRenderState.useTexture)
                flag = currentRenderState.id == textureList[texture].id;

            if (!flag) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));

                currentRenderState.indexCount = 0;
                currentRenderState.id         = textureList[texture].id;
                currentRenderState.useColors  = true;
                currentRenderState.useTexture = true;
                currentRenderState.useFilter  = false;
                currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
                currentRenderState.indexPtr   = drawIndexList;
                renderStateCount++;
            }
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            DrawVertex *vertex1 = &drawVertexList[vertexListSize];
            vertex1->vertX      = x - (pivotX * scaleX);
            vertex1->vertY      = (pivotY * scaleY) + y;
            vertex1->vertZ      = z;
            vertex1->texCoordX  = sprX * textureList[texture].widthN;
            vertex1->texCoordY  = sprY * textureList[texture].heightN;
            vertex1->r          = vertexR;
            vertex1->g          = vertexG;
            vertex1->b          = vertexB;
            vertex1->a          = a;
            if (vertex1->vertY > 76.0) {
                vertex1->texCoordY = (((vertex1->vertY - 76.0) / scaleY) + sprY) * textureList[texture].heightN;
                vertex1->vertY     = 76.0;
            }

            DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
            vertex2->vertX      = ((sprW - pivotX) * scaleX) + x;
            vertex2->vertY      = vertex1->vertY;
            vertex2->vertZ      = z;
            vertex2->texCoordX  = (sprX + sprW) * textureList[texture].widthN;
            vertex2->texCoordY  = vertex1->texCoordY;
            vertex2->r          = vertexR;
            vertex2->g          = vertexG;
            vertex2->b          = vertexB;
            vertex2->a          = a;

            DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
            vertex3->vertX      = vertex1->vertX;
            vertex3->vertY      = y - ((sprH - pivotY) * scaleY);
            vertex3->vertZ      = z;
            vertex3->texCoordX  = vertex1->texCoordX;
            vertex3->texCoordY  = (sprY + sprH) * textureList[texture].heightN;
            vertex3->r          = vertexR;
            vertex3->g          = vertexG;
            vertex3->b          = vertexB;
            vertex3->a          = a;
            if (vertex3->vertY < -76.0) {
                vertex3->texCoordY = (((vertex3->vertY + 76.0) / scaleY) + (sprY + sprH)) * textureList[texture].heightN;
                vertex3->vertY     = -76.0;
            }

            DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
            vertex4->vertX      = vertex2->vertX;
            vertex4->vertY      = vertex3->vertY;
            vertex4->vertZ      = z;
            vertex4->texCoordX  = vertex2->texCoordX;
            vertex4->texCoordY  = vertex3->texCoordY;
            vertex4->r          = vertexR;
            vertex4->g          = vertexG;
            vertex4->b          = vertexB;
            vertex4->a          = a;
            vertexListSize += 4;
            currentRenderState.indexCount += 6;
        }
    }
}

void RenderImageFlipH(float x, float y, float z, float scaleX, float scaleY, float pivotX, float pivotY, float sprW, float sprH, float sprX,
                      float sprY, int alpha, byte texture)
{
    if (vertexListSize < DRAWVERTEX_COUNT && textureList[texture].format) {
        if (renderStateCount < 0) {
            currentRenderState.indexCount = 0;
            currentRenderState.id         = textureList[texture].id;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = true;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }
        else {
            bool flag = false;
            if (currentRenderState.useTexture)
                flag = currentRenderState.id == textureList[texture].id;

            if (!flag) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));

                currentRenderState.indexCount = 0;
                currentRenderState.id         = textureList[texture].id;
                currentRenderState.useColors  = true;
                currentRenderState.useTexture = true;
                currentRenderState.useFilter  = false;
                currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
                currentRenderState.indexPtr   = drawIndexList;
                renderStateCount++;
            }
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            DrawVertex *vertex1 = &drawVertexList[vertexListSize];
            vertex1->vertX      = x - (pivotX * scaleX);
            vertex1->vertY      = (pivotY * scaleY) + y;
            vertex1->vertZ      = z;
            vertex1->texCoordX  = (sprX + sprW) * textureList[texture].widthN;
            vertex1->texCoordY  = sprY * textureList[texture].heightN;
            vertex1->r          = vertexR;
            vertex1->g          = vertexG;
            vertex1->b          = vertexB;
            vertex1->a          = a;

            DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
            vertex2->vertX      = ((sprW - pivotX) * scaleX) + x;
            vertex2->vertY      = vertex1->vertY;
            vertex2->vertZ      = z;
            vertex2->texCoordX  = sprX * textureList[texture].widthN;
            vertex2->texCoordY  = vertex1->texCoordY;
            vertex2->r          = vertexR;
            vertex2->g          = vertexG;
            vertex2->b          = vertexB;
            vertex2->a          = a;

            DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
            vertex3->vertX      = vertex1->vertX;
            vertex3->vertY      = y - ((sprH - pivotY) * scaleY);
            vertex3->vertZ      = z;
            vertex3->texCoordX  = vertex1->texCoordX;
            vertex3->texCoordY  = (sprY + sprH) * textureList[texture].heightN;
            vertex3->r          = vertexR;
            vertex3->g          = vertexG;
            vertex3->b          = vertexB;
            vertex3->a          = a;

            DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
            vertex4->vertX      = vertex2->vertX;
            vertex4->vertY      = vertex3->vertY;
            vertex4->vertZ      = z;
            vertex4->texCoordX  = vertex2->texCoordX;
            vertex4->texCoordY  = vertex3->texCoordY;
            vertex4->r          = vertexR;
            vertex4->g          = vertexG;
            vertex4->b          = vertexB;
            vertex4->a          = a;
            vertexListSize += 4;
            currentRenderState.indexCount += 6;
        }
    }
}

void RenderText(ushort *text, int fontID, float x, float y, int z, float scale, int alpha)
{
    BitmapFont *font = &fontList[fontID];
    float posX       = x;
    float posY       = (font->base * scale) + y;

    if (vertexListSize < DRAWVERTEX_COUNT) {
        if (renderStateCount < 0 || (!currentRenderState.useTexture || currentRenderState.useColors)) {
            if (renderStateCount >= 0) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));
            }
            currentRenderState.indexCount = 0;
            currentRenderState.id         = textureList[font->characters[*text].textureID].id;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = true;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            ushort character = *text++;
            while (character && vertexListSize < DRAWVERTEX_COUNT) {
                BitmapFontCharacter *fontChar = &font->characters[character];
                TextureInfo *texture          = &textureList[fontChar->textureID];

                if (texture->format) {
                    if (character == 1) {
                        posX = x;
                        posY -= (font->lineHeight * scale);
                    }
                    else {
                        if (currentRenderState.id != texture->id && renderStateCount < RENDERSTATE_COUNT) {
                            currentRenderState.indexCount = 0;
                            memcpy(&renderStateList[renderStateCount++], &currentRenderState, sizeof(RenderState));
                            currentRenderState.vertPtr  = &drawVertexList[vertexListSize];
                            currentRenderState.indexPtr = drawIndexList;
                            currentRenderState.id       = texture->id;
                        }

                        DrawVertex *vertex1 = &drawVertexList[vertexListSize];
                        vertex1->vertX      = posX + (fontChar->xOffset * scale);
                        vertex1->vertY      = posY - (fontChar->yOffset * scale);
                        vertex1->vertZ      = z;
                        vertex1->texCoordX  = fontChar->x * texture->widthN;
                        vertex1->texCoordY  = fontChar->y * texture->heightN;
                        vertex1->r          = vertexR;
                        vertex1->g          = vertexG;
                        vertex1->b          = vertexB;
                        vertex1->a          = a;

                        DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
                        vertex2->vertX      = posX + ((fontChar->width + fontChar->xOffset) * scale);
                        vertex2->vertY      = vertex1->vertY;
                        vertex2->vertZ      = z;
                        vertex2->texCoordX  = (fontChar->x + fontChar->width) * texture->widthN;
                        vertex2->texCoordY  = vertex1->texCoordY;
                        vertex2->r          = vertexR;
                        vertex2->g          = vertexG;
                        vertex2->b          = vertexB;
                        vertex2->a          = a;

                        DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
                        vertex3->vertX      = vertex1->vertX;
                        vertex3->vertY      = posY - ((fontChar->height + fontChar->yOffset) * scale);
                        vertex3->vertZ      = z;
                        vertex3->texCoordX  = vertex1->texCoordX;
                        vertex3->texCoordY  = (fontChar->y + fontChar->height) * texture->heightN;
                        vertex3->r          = vertexR;
                        vertex3->g          = vertexG;
                        vertex3->b          = vertexB;
                        vertex3->a          = a;

                        DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
                        vertex4->vertX      = vertex2->vertX;
                        vertex4->vertY      = vertex3->vertY;
                        vertex4->vertZ      = z;
                        vertex4->texCoordX  = vertex2->texCoordX;
                        vertex4->texCoordY  = vertex3->texCoordY;
                        vertex4->r          = vertexR;
                        vertex4->g          = vertexG;
                        vertex4->b          = vertexB;
                        vertex4->a          = a;
                        vertexListSize += 4;
                        currentRenderState.indexCount += 6;
                    }
                }
                posX += (fontChar->xAdvance * scale);
                character = *text++;
            }
        }
    }
}
void RenderTextClipped(ushort *text, int fontID, float x, float y, int z, float scale, int alpha)
{
    BitmapFont *font = &fontList[fontID];
    float posX       = x;
    float posY       = (font->base * scale) + y;

    if (vertexListSize < DRAWVERTEX_COUNT) {
        if (renderStateCount < 0 || (!currentRenderState.useTexture || currentRenderState.useColors)) {
            if (renderStateCount >= 0) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));
            }
            currentRenderState.indexCount = 0;
            currentRenderState.id         = textureList[font->characters[*text].textureID].id;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = true;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            ushort character = *text++;
            while (character && vertexListSize < DRAWVERTEX_COUNT) {
                BitmapFontCharacter *fontChar = &font->characters[character];
                TextureInfo *texture          = &textureList[fontChar->textureID];

                if (texture->format) {
                    if (character == 1) {
                        posX = x;
                        posY -= (font->lineHeight * scale);
                    }
                    else {
                        if (currentRenderState.id != texture->id && renderStateCount < RENDERSTATE_COUNT) {
                            currentRenderState.indexCount = 0;
                            memcpy(&renderStateList[renderStateCount++], &currentRenderState, sizeof(RenderState));
                            currentRenderState.vertPtr  = &drawVertexList[vertexListSize];
                            currentRenderState.indexPtr = drawIndexList;
                            currentRenderState.id       = texture->id;
                        }

                        DrawVertex *vertex1 = &drawVertexList[vertexListSize];
                        vertex1->vertX      = posX + (fontChar->xOffset * scale);
                        vertex1->vertY      = posY - (fontChar->yOffset * scale);
                        vertex1->vertZ      = z;
                        vertex1->texCoordX  = fontChar->x * texture->widthN;
                        vertex1->texCoordY  = fontChar->y * texture->heightN;
                        vertex1->r          = vertexR;
                        vertex1->g          = vertexG;
                        vertex1->b          = vertexB;
                        vertex1->a          = a;
                        if (vertex1->vertY > 76.0) {
                            vertex1->texCoordY = (((vertex1->vertY - 76.0) / scale) + fontChar->y) * texture->heightN;
                            vertex1->vertY     = 76.0;
                        }

                        DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
                        vertex2->vertX      = posX + ((fontChar->width + fontChar->xOffset) * scale);
                        vertex2->vertY      = vertex1->vertY;
                        vertex2->vertZ      = z;
                        vertex2->texCoordX  = (fontChar->x + fontChar->width) * texture->widthN;
                        vertex2->texCoordY  = vertex1->texCoordY;
                        vertex2->r          = vertexR;
                        vertex2->g          = vertexG;
                        vertex2->b          = vertexB;
                        vertex2->a          = a;

                        DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
                        vertex3->vertX      = vertex1->vertX;
                        vertex3->vertY      = posY - ((fontChar->height + fontChar->yOffset) * scale);
                        vertex3->vertZ      = z;
                        vertex3->texCoordX  = vertex1->texCoordX;
                        vertex3->texCoordY  = (fontChar->y + fontChar->height) * texture->heightN;
                        vertex3->r          = vertexR;
                        vertex3->g          = vertexG;
                        vertex3->b          = vertexB;
                        vertex3->a          = a;
                        if (vertex3->vertY < -76.0) {
                            vertex3->texCoordY = (((vertex3->vertY + 76.0) / scale) + (fontChar->y + fontChar->height)) * texture->heightN;
                            vertex3->vertY     = -76.0;
                        }

                        DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
                        vertex4->vertX      = vertex2->vertX;
                        vertex4->vertY      = vertex3->vertY;
                        vertex4->vertZ      = z;
                        vertex4->texCoordX  = vertex2->texCoordX;
                        vertex4->texCoordY  = vertex3->texCoordY;
                        vertex4->r          = vertexR;
                        vertex4->g          = vertexG;
                        vertex4->b          = vertexB;
                        vertex4->a          = a;
                        vertexListSize += 4;
                        currentRenderState.indexCount += 6;
                    }
                }
                posX += (fontChar->xAdvance * scale);
                character = *text++;
            }
        }
    }
}

void RenderRect(float x, float y, float z, float w, float h, byte r, byte g, byte b, int alpha)
{
    if (vertexListSize < DRAWVERTEX_COUNT) {
        if (renderStateCount < 0 || (currentRenderState.useTexture || !currentRenderState.useColors)) {
            if (renderStateCount >= 0) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));
            }

            currentRenderState.indexCount = 0;
            currentRenderState.id         = 0;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = false;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            DrawVertex *vertex1 = &drawVertexList[vertexListSize];
            vertex1->vertX      = x;
            vertex1->vertY      = y;
            vertex1->vertZ      = z;
            vertex1->r          = r;
            vertex1->g          = g;
            vertex1->b          = b;
            vertex1->a          = a;

            DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
            vertex2->vertX      = w + x;
            vertex2->vertY      = y;
            vertex2->vertZ      = z;
            vertex2->r          = r;
            vertex2->g          = g;
            vertex2->b          = b;
            vertex2->a          = a;

            DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
            vertex3->vertX      = x;
            vertex3->vertY      = y - h;
            vertex3->vertZ      = z;
            vertex3->r          = r;
            vertex3->g          = g;
            vertex3->b          = b;
            vertex3->a          = a;

            DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
            vertex4->vertX      = vertex2->vertX;
            vertex4->vertY      = y - h;
            vertex4->vertZ      = z;
            vertex4->r          = r;
            vertex4->g          = g;
            vertex4->b          = b;
            vertex4->a          = a;

            vertexListSize += 4;
            currentRenderState.indexCount += 6;
        }
    }
}

#if !RETRO_USE_ORIGINAL_CODE
void RenderRectClipped(float x, float y, float z, float w, float h, byte r, byte g, byte b, int alpha)
{
    if (vertexListSize < DRAWVERTEX_COUNT) {
        if (renderStateCount < 0 || (currentRenderState.useTexture || !currentRenderState.useColors)) {
            if (renderStateCount >= 0) {
                RenderState *state = &renderStateList[renderStateCount];
                memcpy(state, &currentRenderState, sizeof(RenderState));
            }

            currentRenderState.indexCount = 0;
            currentRenderState.id         = 0;
            currentRenderState.useColors  = true;
            currentRenderState.useTexture = false;
            currentRenderState.useFilter  = false;
            currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
            currentRenderState.indexPtr   = drawIndexList;
            renderStateCount++;
        }

        if (renderStateCount < RENDERSTATE_COUNT) {
            int a = 0;
            if (alpha >= 0)
                a = alpha;
            if (a > 0xFF)
                a = 0xFF;

            DrawVertex *vertex1 = &drawVertexList[vertexListSize];
            vertex1->vertX      = x;
            vertex1->vertY      = y;
            vertex1->vertZ      = z;
            vertex1->r          = r;
            vertex1->g          = g;
            vertex1->b          = b;
            vertex1->a          = a;
            if (vertex1->vertY > 76.0)
                vertex1->vertY = 76.0;

            DrawVertex *vertex2 = &drawVertexList[vertexListSize + 1];
            vertex2->vertX      = w + x;
            vertex2->vertY      = y;
            vertex2->vertZ      = z;
            vertex2->r          = r;
            vertex2->g          = g;
            vertex2->b          = b;
            vertex2->a          = a;
            if (vertex2->vertY > 76.0)
                vertex2->vertY = 76.0;

            DrawVertex *vertex3 = &drawVertexList[vertexListSize + 2];
            vertex3->vertX      = x;
            vertex3->vertY      = y - h;
            vertex3->vertZ      = z;
            vertex3->r          = r;
            vertex3->g          = g;
            vertex3->b          = b;
            vertex3->a          = a;
            if (vertex3->vertY < -76.0)
                vertex3->vertY = -76.0;

            DrawVertex *vertex4 = &drawVertexList[vertexListSize + 3];
            vertex4->vertX      = vertex2->vertX;
            vertex4->vertY      = y - h;
            vertex4->vertZ      = z;
            vertex4->r          = r;
            vertex4->g          = g;
            vertex4->b          = b;
            vertex4->a          = a;
            if (vertex4->vertY < -76.0)
                vertex4->vertY = -76.0;

            vertexListSize += 4;
            currentRenderState.indexCount += 6;
        }
    }
}
#endif

void RenderMesh(MeshInfo *mesh, byte type, byte depthTest)
{
    if (!mesh)
        return;

    if (renderStateCount < RENDERSTATE_COUNT) {
        if (currentRenderState.indexCount) {
            RenderState *state = &renderStateList[renderStateCount++];
            memcpy(state, &currentRenderState, sizeof(RenderState));
        }

        currentRenderState.vertPtr    = mesh->vertices;
        currentRenderState.indexPtr   = mesh->indices;
        currentRenderState.indexCount = mesh->indexCount * 3;
        if (mesh->textureID >= TEXTURE_COUNT) {
            currentRenderState.useTexture = false;
            currentRenderState.id         = 0;
        }
        else {
            currentRenderState.useTexture = true;
            currentRenderState.id         = textureList[mesh->textureID].id;
        }

        switch (type) {
            case MESH_COLORS:
                currentRenderState.useColors  = true;
                currentRenderState.useNormals = false;
                break;
            case MESH_NORMALS:
                currentRenderState.useColors  = false;
                currentRenderState.useNormals = true;
                break;
            case MESH_COLORS_NORMALS:
                currentRenderState.useColors  = true;
                currentRenderState.useNormals = true;
                break;
        }
        currentRenderState.depthTest = depthTest;

        RenderState *state = &renderStateList[renderStateCount];
        memcpy(state, &currentRenderState, sizeof(RenderState));

        currentRenderState.indexCount = 0;
        currentRenderState.id         = 0;
        currentRenderState.useColors  = true;
        currentRenderState.useTexture = false;
        currentRenderState.useNormals = false;
        currentRenderState.depthTest  = false;
        currentRenderState.useFilter  = false;
        currentRenderState.vertPtr    = &drawVertexList[vertexListSize];
        currentRenderState.indexPtr   = drawIndexList;

        renderStateCount++;
    }
}