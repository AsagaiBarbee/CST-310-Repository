
#ifndef MINI_GLAD_GL_H
#define MINI_GLAD_GL_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stddef.h>
typedef unsigned int GLenum; typedef unsigned char GLboolean; typedef unsigned int GLbitfield;
typedef signed char GLbyte; typedef short GLshort; typedef int GLint; typedef unsigned char GLubyte;
typedef unsigned short GLushort; typedef unsigned int GLuint; typedef int GLsizei;
typedef float GLfloat; typedef double GLdouble; typedef ptrdiff_t GLsizeiptr; typedef char GLchar;
#define GL_COLOR_BUFFER_BIT 0x00004000
#define GL_DEPTH_BUFFER_BIT 0x00000100
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STATIC_DRAW 0x88E4
#define GL_FLOAT 0x1406
#define GL_TRIANGLES 0x0004
#define GL_UNSIGNED_INT 0x1405
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_DEPTH_TEST 0x0B71
int gladLoadGL(void);
extern void (*glGenVertexArrays)(GLsizei, GLuint*);
extern void (*glBindVertexArray)(GLuint);
extern void (*glGenBuffers)(GLsizei, GLuint*);
extern void (*glBindBuffer)(GLenum, GLuint);
extern void (*glBufferData)(GLenum, ptrdiff_t, const void*, GLenum);
extern void (*glEnableVertexAttribArray)(GLuint);
extern void (*glVertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
extern void (*glUseProgram)(GLuint);
extern GLuint (*glCreateShader)(GLenum);
extern void (*glShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
extern void (*glCompileShader)(GLuint);
extern void (*glGetShaderiv)(GLuint, GLenum, GLint*);
extern void (*glGetShaderInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
extern GLuint (*glCreateProgram)(void);
extern void (*glAttachShader)(GLuint, GLuint);
extern void (*glLinkProgram)(GLuint);
extern void (*glGetProgramiv)(GLuint, GLenum, GLint*);
extern void (*glGetProgramInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
extern void (*glDeleteShader)(GLuint);
extern void (*glUniformMatrix4fv)(GLint, GLsizei, GLboolean, const float*);
extern void (*glUniform3f)(GLint, float, float, float);
extern GLint (*glGetUniformLocation)(GLuint, const char*);
extern void (*glDrawElements)(GLenum, GLsizei, GLenum, const void*);
extern void (*glClearColor)(float,float,float,float);
extern void (*glClear)(GLbitfield);
extern void (*glEnable)(GLenum);
extern void (*glViewport)(GLint, GLint, GLsizei, GLsizei);
#ifdef __cplusplus
}
#endif
#endif
