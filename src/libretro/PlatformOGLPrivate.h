/*
    Copyright 2023 Jesse Talavera-Greenberg

    melonDS DS is free software: you can redistribute it and/or modify it under
    the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    melonDS DS is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along
    with melonDS DS. If not, see http://www.gnu.org/licenses/.
*/

#ifndef MELONDS_DS_PLATFORMOGLPRIVATE_H
#define MELONDS_DS_PLATFORMOGLPRIVATE_H

#if defined(__APPLE__) && !defined(GL_SILENCE_DEPRECATION)
#define GL_SILENCE_DEPRECATION
#endif

#if defined(HAVE_OPENGLES) && !defined(GL_GLES_PROTOTYPES)
#define GL_GLES_PROTOTYPES 0
#endif

#if defined(HAVE_OPENGL) || defined(HAVE_OPENGLES)
#include <glsym/glsym.h>
#endif

#if defined(HAVE_OPENGLES)
#if defined(HAVE_OPENGLES32)
#include <GLES3/gl32.h>
#elif defined(HAVE_OPENGLES31)
#include <GLES3/gl31.h>
#endif
#endif

#ifndef GL_BUFFER
#define GL_BUFFER 0x82E0
#endif

#ifndef GL_PROGRAM
#define GL_PROGRAM 0x82E2
#endif

#ifndef GL_VERTEX_ARRAY
#define GL_VERTEX_ARRAY 0x8074
#endif

#ifndef GL_SHADER
#define GL_SHADER 0x82E1
#endif

#ifndef GL_SHADER_STORAGE_BUFFER
#define GL_SHADER_STORAGE_BUFFER 0x90D2
#endif

#ifndef GL_COMPUTE_SHADER
#define GL_COMPUTE_SHADER 0x91B9
#endif

#ifndef GL_DISPATCH_INDIRECT_BUFFER
#define GL_DISPATCH_INDIRECT_BUFFER 0x90EE
#endif

#ifndef GL_SHADER_STORAGE_BARRIER_BIT
#define GL_SHADER_STORAGE_BARRIER_BIT 0x2000
#endif

#ifndef GL_SHADER_IMAGE_ACCESS_BARRIER_BIT
#define GL_SHADER_IMAGE_ACCESS_BARRIER_BIT 0x00000020
#endif

#ifndef GL_TEXTURE_FETCH_BARRIER_BIT
#define GL_TEXTURE_FETCH_BARRIER_BIT 0x00000008
#endif

#ifndef GL_COMMAND_BARRIER_BIT
#define GL_COMMAND_BARRIER_BIT 0x00000040
#endif

#ifndef GL_MAJOR_VERSION
#define GL_MAJOR_VERSION 0x821B
#endif

#ifndef GL_MINOR_VERSION
#define GL_MINOR_VERSION 0x821C
#endif

#ifndef GL_TEXTURE_BUFFER
#define GL_TEXTURE_BUFFER 0x8C2A
#endif

#ifndef GL_CLAMP_TO_BORDER
#define GL_CLAMP_TO_BORDER 0x812D
#endif

#ifndef GL_READ_ONLY
#define GL_READ_ONLY 0x88B8
#endif

#ifndef GL_WRITE_ONLY
#define GL_WRITE_ONLY 0x88B9
#endif

#if defined(HAVE_OPENGL) && !defined(HAVE_OPENGLES)
// glsym.h doesn't have wrappers for OpenGL 1.x functions,
// so we define our own equivalents
// to ensure the core uses the correct ones.
// If melonDS or the core starts using another OpenGL 1.0/1.1 function,
// add it here and to melondsds_base_gl_symbol_map in glsym_private.cpp.
// nx_glsym.h defines typedefs for those function pointers,
// but rglgen's pointer array only includes entries for them
// if HAVE_LIBNX is defined, and I don't want to enable it project-wide.

typedef void (APIENTRYP MDSGLSYMGLBINDTEXTUREPROC) (GLenum target, GLuint texture);
typedef void (APIENTRYP MDSGLSYMGLBLENDFUNCPROC) (GLenum sfactor, GLenum dfactor);
typedef void (APIENTRYP MDSGLSYMGLCLEARPROC) (GLbitfield mask);
typedef void (APIENTRYP MDSGLSYMGLCLEARCOLORPROC) (GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
typedef void (APIENTRYP MDSGLSYMGLCLEARDEPTHPROC) (GLdouble depth);
typedef void (APIENTRYP MDSGLSYMGLCOLORMASKPROC) (GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha);
typedef void (APIENTRYP MDSGLSYMGLCULLFACEPROC) (GLenum mode);
typedef void (APIENTRYP MDSGLSYMGLDELETETEXTURESPROC) (GLsizei n, const GLuint *textures);
typedef void (APIENTRYP MDSGLSYMGLDEPTHFUNCPROC) (GLenum func);
typedef void (APIENTRYP MDSGLSYMGLDEPTHMASKPROC) (GLboolean flag);
typedef void (APIENTRYP MDSGLSYMGLDEPTHRANGEPROC) (GLdouble n, GLdouble f);
typedef void (APIENTRYP MDSGLSYMGLDISABLEPROC) (GLenum cap);
typedef void (APIENTRYP MDSGLSYMGLDRAWARRAYSPROC) (GLenum mode, GLint first, GLsizei count);
typedef void (APIENTRYP MDSGLSYMGLDRAWBUFFERPROC) (GLenum buf);
typedef void (APIENTRYP MDSGLSYMGLDRAWELEMENTSPROC) (GLenum mode, GLsizei count, GLenum type, const void *indices);
typedef void (APIENTRYP MDSGLSYMGLENABLEPROC) (GLenum cap);
typedef void (APIENTRYP MDSGLSYMGLFLUSHPROC) (void);
typedef void (APIENTRYP MDSGLSYMGLFRONTFACEPROC) (GLenum mode);
typedef void (APIENTRYP MDSGLSYMGLGENTEXTURESPROC) (GLsizei n, GLuint *textures);
typedef GLenum (APIENTRYP MDSGLSYMGLGETERRORPROC) (void);
typedef void (APIENTRYP MDSGLSYMGLGETINTEGERVPROC) (GLenum pname, GLint *data);
typedef const GLubyte *(APIENTRYP MDSGLSYMGLGETSTRINGPROC) (GLenum name);
typedef void (APIENTRYP MDSGLSYMGLGETTEXIMAGEPROC) (GLenum target, GLint level, GLenum format, GLenum type, void *pixels);
typedef void (APIENTRYP MDSGLSYMGLLINEWIDTHPROC) (GLfloat width);
typedef void (APIENTRYP MDSGLSYMGLPIXELSTOREIPROC) (GLenum pname, GLint param);
typedef void (APIENTRYP MDSGLSYMGLPOLYGONMODEPROC) (GLenum face, GLenum mode);
typedef void (APIENTRYP MDSGLSYMGLPOLYGONOFFSETPROC) (GLfloat factor, GLfloat units);
typedef void (APIENTRYP MDSGLSYMGLREADBUFFERPROC) (GLenum src);
typedef void (APIENTRYP MDSGLSYMGLREADPIXELSPROC) (GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels);
typedef void (APIENTRYP MDSGLSYMGLSCISSORPROC) (GLint x, GLint y, GLsizei width, GLsizei height);
typedef void (APIENTRYP MDSGLSYMGLSTENCILFUNCPROC) (GLenum func, GLint ref, GLuint mask);
typedef void (APIENTRYP MDSGLSYMGLSTENCILMASKPROC) (GLuint mask);
typedef void (APIENTRYP MDSGLSYMGLSTENCILOPPROC) (GLenum sfail, GLenum dpfail, GLenum dppass);
typedef void (APIENTRYP MDSGLSYMGLTEXIMAGE2DPROC) (GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels);
typedef void (APIENTRYP MDSGLSYMGLTEXPARAMETERIPROC) (GLenum target, GLenum pname, GLint param);
typedef void (APIENTRYP MDSGLSYMGLTEXSUBIMAGE2DPROC) (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels);
typedef void (APIENTRYP MDSGLSYMGLVIEWPORTPROC) (GLint x, GLint y, GLsizei width, GLsizei height);

RETRO_BEGIN_DECLS

extern MDSGLSYMGLBINDTEXTUREPROC melondsds_glBindTexture;
extern MDSGLSYMGLBLENDFUNCPROC melondsds_glBlendFunc;
extern MDSGLSYMGLCLEARPROC melondsds_glClear;
extern MDSGLSYMGLCLEARCOLORPROC melondsds_glClearColor;
extern MDSGLSYMGLCLEARDEPTHPROC melondsds_glClearDepth;
extern MDSGLSYMGLCOLORMASKPROC melondsds_glColorMask;
extern MDSGLSYMGLCULLFACEPROC melondsds_glCullFace;
extern MDSGLSYMGLDELETETEXTURESPROC melondsds_glDeleteTextures;
extern MDSGLSYMGLDEPTHFUNCPROC melondsds_glDepthFunc;
extern MDSGLSYMGLDEPTHMASKPROC melondsds_glDepthMask;
extern MDSGLSYMGLDEPTHRANGEPROC melondsds_glDepthRange;
extern MDSGLSYMGLDISABLEPROC melondsds_glDisable;
extern MDSGLSYMGLDRAWARRAYSPROC melondsds_glDrawArrays;
extern MDSGLSYMGLDRAWBUFFERPROC melondsds_glDrawBuffer;
extern MDSGLSYMGLDRAWELEMENTSPROC melondsds_glDrawElements;
extern MDSGLSYMGLENABLEPROC melondsds_glEnable;
extern MDSGLSYMGLFLUSHPROC melondsds_glFlush;
extern MDSGLSYMGLFRONTFACEPROC melondsds_glFrontFace;
extern MDSGLSYMGLGENTEXTURESPROC melondsds_glGenTextures;
extern MDSGLSYMGLGETERRORPROC melondsds_glGetError;
extern MDSGLSYMGLGETINTEGERVPROC melondsds_glGetIntegerv;
extern MDSGLSYMGLGETSTRINGPROC melondsds_glGetString;
extern MDSGLSYMGLGETTEXIMAGEPROC melondsds_glGetTexImage;
extern MDSGLSYMGLLINEWIDTHPROC melondsds_glLineWidth;
extern MDSGLSYMGLPIXELSTOREIPROC melondsds_glPixelStorei;
extern MDSGLSYMGLPOLYGONMODEPROC melondsds_glPolygonMode;
extern MDSGLSYMGLPOLYGONOFFSETPROC melondsds_glPolygonOffset;
extern MDSGLSYMGLREADBUFFERPROC melondsds_glReadBuffer;
extern MDSGLSYMGLREADPIXELSPROC melondsds_glReadPixels;
extern MDSGLSYMGLSCISSORPROC melondsds_glScissor;
extern MDSGLSYMGLSTENCILFUNCPROC melondsds_glStencilFunc;
extern MDSGLSYMGLSTENCILMASKPROC melondsds_glStencilMask;
extern MDSGLSYMGLSTENCILOPPROC melondsds_glStencilOp;
extern MDSGLSYMGLTEXIMAGE2DPROC melondsds_glTexImage2D;
extern MDSGLSYMGLTEXPARAMETERIPROC melondsds_glTexParameteri;
extern MDSGLSYMGLTEXSUBIMAGE2DPROC melondsds_glTexSubImage2D;
extern MDSGLSYMGLVIEWPORTPROC melondsds_glViewport;

extern const struct rglgen_sym_map melondsds_base_gl_symbol_map[];
extern const struct rglgen_sym_map melondsds_desktop_gl_symbol_map[];

RETRO_END_DECLS

#define glBindTexture melondsds_glBindTexture
#define glBlendFunc melondsds_glBlendFunc
#define glClear melondsds_glClear
#define glClearColor melondsds_glClearColor
#define glClearDepth melondsds_glClearDepth
#define glColorMask melondsds_glColorMask
#define glCullFace melondsds_glCullFace
#define glDeleteTextures melondsds_glDeleteTextures
#define glDepthFunc melondsds_glDepthFunc
#define glDepthMask melondsds_glDepthMask
#define glDepthRange melondsds_glDepthRange
#define glDisable melondsds_glDisable
#define glDrawArrays melondsds_glDrawArrays
#define glDrawBuffer melondsds_glDrawBuffer
#define glDrawElements melondsds_glDrawElements
#define glEnable melondsds_glEnable
#define glFlush melondsds_glFlush
#define glFrontFace melondsds_glFrontFace
#define glGenTextures melondsds_glGenTextures
#define glGetError melondsds_glGetError
#define glGetIntegerv melondsds_glGetIntegerv
#define glGetString melondsds_glGetString
#define glGetTexImage melondsds_glGetTexImage
#define glLineWidth melondsds_glLineWidth
#define glPixelStorei melondsds_glPixelStorei
#define glPolygonMode melondsds_glPolygonMode
#define glPolygonOffset melondsds_glPolygonOffset
#define glReadBuffer melondsds_glReadBuffer
#define glReadPixels melondsds_glReadPixels
#define glScissor melondsds_glScissor
#define glStencilFunc melondsds_glStencilFunc
#define glStencilMask melondsds_glStencilMask
#define glStencilOp melondsds_glStencilOp
#define glTexImage2D melondsds_glTexImage2D
#define glTexParameteri melondsds_glTexParameteri
#define glTexSubImage2D melondsds_glTexSubImage2D
#define glViewport melondsds_glViewport

#endif

#ifdef HAVE_OPENGLES
// Every OpenGL ES function is loaded dynamically at runtime through the frontend's
// get_proc_address (with GL_GLES_PROTOTYPES=0) so the core does not hard-link against
// libGLESv2/libGLESv3. This avoids GLVND vs vendor driver conflicts (e.g. libmali)
// and lets a GLES 3.2 build load cleanly on devices that only expose GLES 3.0/3.1.

#ifndef GL_ES_VERSION_3_1
typedef void (GL_APIENTRYP PFNGLBINDIMAGETEXTUREPROC) (GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format);
typedef void (GL_APIENTRYP PFNGLDISPATCHCOMPUTEPROC) (GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z);
typedef void (GL_APIENTRYP PFNGLDISPATCHCOMPUTEINDIRECTPROC) (GLintptr indirect);
typedef void (GL_APIENTRYP PFNGLMEMORYBARRIERPROC) (GLbitfield barriers);
#endif

#ifndef GL_ES_VERSION_3_2
typedef void (GL_APIENTRYP PFNGLCOLORMASKIPROC) (GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a);
typedef void (GL_APIENTRYP PFNGLTEXBUFFERPROC) (GLenum target, GLenum internalformat, GLuint buffer);
typedef void (GL_APIENTRYP PFNGLOBJECTLABELPROC) (GLenum identifier, GLuint name, GLsizei length, const GLchar *label);
typedef void (GL_APIENTRYP PFNGLOBJECTPTRLABELPROC) (const void *ptr, GLsizei length, const GLchar *label);
#endif

RETRO_BEGIN_DECLS

extern PFNGLACTIVETEXTUREPROC melondsds_glActiveTexture;
extern PFNGLATTACHSHADERPROC melondsds_glAttachShader;
extern PFNGLBINDATTRIBLOCATIONPROC melondsds_glBindAttribLocation;
extern PFNGLBINDBUFFERPROC melondsds_glBindBuffer;
extern PFNGLBINDBUFFERBASEPROC melondsds_glBindBufferBase;
extern PFNGLBINDFRAMEBUFFERPROC melondsds_glBindFramebuffer;
extern PFNGLBINDSAMPLERPROC melondsds_glBindSampler;
extern PFNGLBINDTEXTUREPROC melondsds_glBindTexture;
extern PFNGLBINDVERTEXARRAYPROC melondsds_glBindVertexArray;
extern PFNGLBLENDCOLORPROC melondsds_glBlendColor;
extern PFNGLBLENDEQUATIONSEPARATEPROC melondsds_glBlendEquationSeparate;
extern PFNGLBLENDFUNCPROC melondsds_glBlendFunc;
extern PFNGLBLENDFUNCSEPARATEPROC melondsds_glBlendFuncSeparate;
extern PFNGLBLITFRAMEBUFFERPROC melondsds_glBlitFramebuffer;
extern PFNGLBUFFERDATAPROC melondsds_glBufferData;
extern PFNGLBUFFERSUBDATAPROC melondsds_glBufferSubData;
extern PFNGLCHECKFRAMEBUFFERSTATUSPROC melondsds_glCheckFramebufferStatus;
extern PFNGLCLEARPROC melondsds_glClear;
extern PFNGLCLEARCOLORPROC melondsds_glClearColor;
extern PFNGLCLEARDEPTHFPROC melondsds_glClearDepthf;
extern PFNGLCLIENTWAITSYNCPROC melondsds_glClientWaitSync;
extern PFNGLCOLORMASKPROC melondsds_glColorMask;
extern PFNGLCOMPILESHADERPROC melondsds_glCompileShader;
extern PFNGLCREATEPROGRAMPROC melondsds_glCreateProgram;
extern PFNGLCREATESHADERPROC melondsds_glCreateShader;
extern PFNGLCULLFACEPROC melondsds_glCullFace;
extern PFNGLDELETEBUFFERSPROC melondsds_glDeleteBuffers;
extern PFNGLDELETEFRAMEBUFFERSPROC melondsds_glDeleteFramebuffers;
extern PFNGLDELETEPROGRAMPROC melondsds_glDeleteProgram;
extern PFNGLDELETESAMPLERSPROC melondsds_glDeleteSamplers;
extern PFNGLDELETESHADERPROC melondsds_glDeleteShader;
extern PFNGLDELETESYNCPROC melondsds_glDeleteSync;
extern PFNGLDELETETEXTURESPROC melondsds_glDeleteTextures;
extern PFNGLDELETEVERTEXARRAYSPROC melondsds_glDeleteVertexArrays;
extern PFNGLDEPTHFUNCPROC melondsds_glDepthFunc;
extern PFNGLDEPTHMASKPROC melondsds_glDepthMask;
extern PFNGLDEPTHRANGEFPROC melondsds_glDepthRangef;
extern PFNGLDETACHSHADERPROC melondsds_glDetachShader;
extern PFNGLDISABLEPROC melondsds_glDisable;
extern PFNGLDRAWARRAYSPROC melondsds_glDrawArrays;
extern PFNGLDRAWBUFFERSPROC melondsds_glDrawBuffers;
extern PFNGLDRAWELEMENTSPROC melondsds_glDrawElements;
extern PFNGLENABLEPROC melondsds_glEnable;
extern PFNGLENABLEVERTEXATTRIBARRAYPROC melondsds_glEnableVertexAttribArray;
extern PFNGLFENCESYNCPROC melondsds_glFenceSync;
extern PFNGLFLUSHPROC melondsds_glFlush;
extern PFNGLFRAMEBUFFERTEXTURE2DPROC melondsds_glFramebufferTexture2D;
extern PFNGLFRAMEBUFFERTEXTURELAYERPROC melondsds_glFramebufferTextureLayer;
extern PFNGLFRONTFACEPROC melondsds_glFrontFace;
extern PFNGLGENBUFFERSPROC melondsds_glGenBuffers;
extern PFNGLGENFRAMEBUFFERSPROC melondsds_glGenFramebuffers;
extern PFNGLGENSAMPLERSPROC melondsds_glGenSamplers;
extern PFNGLGENTEXTURESPROC melondsds_glGenTextures;
extern PFNGLGENVERTEXARRAYSPROC melondsds_glGenVertexArrays;
extern PFNGLGETERRORPROC melondsds_glGetError;
extern PFNGLGETINTEGERVPROC melondsds_glGetIntegerv;
extern PFNGLGETPROGRAMINFOLOGPROC melondsds_glGetProgramInfoLog;
extern PFNGLGETPROGRAMIVPROC melondsds_glGetProgramiv;
extern PFNGLGETSHADERINFOLOGPROC melondsds_glGetShaderInfoLog;
extern PFNGLGETSHADERIVPROC melondsds_glGetShaderiv;
extern PFNGLGETSTRINGPROC melondsds_glGetString;
extern PFNGLGETSTRINGIPROC melondsds_glGetStringi;
extern PFNGLGETUNIFORMBLOCKINDEXPROC melondsds_glGetUniformBlockIndex;
extern PFNGLGETUNIFORMLOCATIONPROC melondsds_glGetUniformLocation;
extern PFNGLISFRAMEBUFFERPROC melondsds_glIsFramebuffer;
extern PFNGLLINEWIDTHPROC melondsds_glLineWidth;
extern PFNGLLINKPROGRAMPROC melondsds_glLinkProgram;
extern PFNGLMAPBUFFERRANGEPROC melondsds_glMapBufferRange;
extern PFNGLPIXELSTOREIPROC melondsds_glPixelStorei;
extern PFNGLPOLYGONOFFSETPROC melondsds_glPolygonOffset;
extern PFNGLREADBUFFERPROC melondsds_glReadBuffer;
extern PFNGLREADPIXELSPROC melondsds_glReadPixels;
extern PFNGLSAMPLERPARAMETERIPROC melondsds_glSamplerParameteri;
extern PFNGLSCISSORPROC melondsds_glScissor;
extern PFNGLSHADERSOURCEPROC melondsds_glShaderSource;
extern PFNGLSTENCILFUNCPROC melondsds_glStencilFunc;
extern PFNGLSTENCILMASKPROC melondsds_glStencilMask;
extern PFNGLSTENCILOPPROC melondsds_glStencilOp;
extern PFNGLTEXIMAGE2DPROC melondsds_glTexImage2D;
extern PFNGLTEXIMAGE3DPROC melondsds_glTexImage3D;
extern PFNGLTEXPARAMETERIPROC melondsds_glTexParameteri;
extern PFNGLTEXSTORAGE2DPROC melondsds_glTexStorage2D;
extern PFNGLTEXSTORAGE3DPROC melondsds_glTexStorage3D;
extern PFNGLTEXSUBIMAGE2DPROC melondsds_glTexSubImage2D;
extern PFNGLTEXSUBIMAGE3DPROC melondsds_glTexSubImage3D;
extern PFNGLUNIFORM1FPROC melondsds_glUniform1f;
extern PFNGLUNIFORM1IPROC melondsds_glUniform1i;
extern PFNGLUNIFORM1UIPROC melondsds_glUniform1ui;
extern PFNGLUNIFORM2FPROC melondsds_glUniform2f;
extern PFNGLUNIFORM4UIPROC melondsds_glUniform4ui;
extern PFNGLUNIFORMBLOCKBINDINGPROC melondsds_glUniformBlockBinding;
extern PFNGLUNMAPBUFFERPROC melondsds_glUnmapBuffer;
extern PFNGLUSEPROGRAMPROC melondsds_glUseProgram;
extern PFNGLVERTEXATTRIBIPOINTERPROC melondsds_glVertexAttribIPointer;
extern PFNGLVERTEXATTRIBPOINTERPROC melondsds_glVertexAttribPointer;
extern PFNGLVIEWPORTPROC melondsds_glViewport;

// OpenGL ES 3.1 / 3.2 optional symbols (resolved if supported, checked at runtime)
extern PFNGLBINDIMAGETEXTUREPROC melondsds_glBindImageTexture;
extern PFNGLDISPATCHCOMPUTEPROC melondsds_glDispatchCompute;
extern PFNGLDISPATCHCOMPUTEINDIRECTPROC melondsds_glDispatchComputeIndirect;
extern PFNGLMEMORYBARRIERPROC melondsds_glMemoryBarrier;
extern PFNGLCOLORMASKIPROC melondsds_glColorMaski;
extern PFNGLTEXBUFFERPROC melondsds_glTexBuffer;
extern PFNGLOBJECTLABELPROC melondsds_glObjectLabel;
extern PFNGLOBJECTPTRLABELPROC melondsds_glObjectPtrLabel;

extern const struct rglgen_sym_map melondsds_gles30_symbol_map[];
extern const struct rglgen_sym_map melondsds_gles31_32_symbol_map[];

RETRO_END_DECLS

#define glActiveTexture melondsds_glActiveTexture
#define glAttachShader melondsds_glAttachShader
#define glBindAttribLocation melondsds_glBindAttribLocation
#define glBindBuffer melondsds_glBindBuffer
#define glBindBufferBase melondsds_glBindBufferBase
#define glBindFramebuffer melondsds_glBindFramebuffer
#define glBindSampler melondsds_glBindSampler
#define glBindTexture melondsds_glBindTexture
#define glBindVertexArray melondsds_glBindVertexArray
#define glBlendColor melondsds_glBlendColor
#define glBlendEquationSeparate melondsds_glBlendEquationSeparate
#define glBlendFunc melondsds_glBlendFunc
#define glBlendFuncSeparate melondsds_glBlendFuncSeparate
#define glBlitFramebuffer melondsds_glBlitFramebuffer
#define glBufferData melondsds_glBufferData
#define glBufferSubData melondsds_glBufferSubData
#define glCheckFramebufferStatus melondsds_glCheckFramebufferStatus
#define glClear melondsds_glClear
#define glClearColor melondsds_glClearColor
#define glClearDepthf melondsds_glClearDepthf
#define glClientWaitSync melondsds_glClientWaitSync
#define glColorMask melondsds_glColorMask
#define glCompileShader melondsds_glCompileShader
#define glCreateProgram melondsds_glCreateProgram
#define glCreateShader melondsds_glCreateShader
#define glCullFace melondsds_glCullFace
#define glDeleteBuffers melondsds_glDeleteBuffers
#define glDeleteFramebuffers melondsds_glDeleteFramebuffers
#define glDeleteProgram melondsds_glDeleteProgram
#define glDeleteSamplers melondsds_glDeleteSamplers
#define glDeleteShader melondsds_glDeleteShader
#define glDeleteSync melondsds_glDeleteSync
#define glDeleteTextures melondsds_glDeleteTextures
#define glDeleteVertexArrays melondsds_glDeleteVertexArrays
#define glDepthFunc melondsds_glDepthFunc
#define glDepthMask melondsds_glDepthMask
#define glDepthRangef melondsds_glDepthRangef
#define glDetachShader melondsds_glDetachShader
#define glDisable melondsds_glDisable
#define glDrawArrays melondsds_glDrawArrays
#define glDrawBuffers melondsds_glDrawBuffers
#define glDrawElements melondsds_glDrawElements
#define glEnable melondsds_glEnable
#define glEnableVertexAttribArray melondsds_glEnableVertexAttribArray
#define glFenceSync melondsds_glFenceSync
#define glFlush melondsds_glFlush
#define glFramebufferTexture2D melondsds_glFramebufferTexture2D
#define glFramebufferTextureLayer melondsds_glFramebufferTextureLayer
#define glFrontFace melondsds_glFrontFace
#define glGenBuffers melondsds_glGenBuffers
#define glGenFramebuffers melondsds_glGenFramebuffers
#define glGenSamplers melondsds_glGenSamplers
#define glGenTextures melondsds_glGenTextures
#define glGenVertexArrays melondsds_glGenVertexArrays
#define glGetError melondsds_glGetError
#define glGetIntegerv melondsds_glGetIntegerv
#define glGetProgramInfoLog melondsds_glGetProgramInfoLog
#define glGetProgramiv melondsds_glGetProgramiv
#define glGetShaderInfoLog melondsds_glGetShaderInfoLog
#define glGetShaderiv melondsds_glGetShaderiv
#define glGetString melondsds_glGetString
#define glGetStringi melondsds_glGetStringi
#define glGetUniformBlockIndex melondsds_glGetUniformBlockIndex
#define glGetUniformLocation melondsds_glGetUniformLocation
#define glIsFramebuffer melondsds_glIsFramebuffer
#define glLineWidth melondsds_glLineWidth
#define glLinkProgram melondsds_glLinkProgram
#define glMapBufferRange melondsds_glMapBufferRange
#define glPixelStorei melondsds_glPixelStorei
#define glPolygonOffset melondsds_glPolygonOffset
#define glReadBuffer melondsds_glReadBuffer
#define glReadPixels melondsds_glReadPixels
#define glSamplerParameteri melondsds_glSamplerParameteri
#define glScissor melondsds_glScissor
#define glShaderSource melondsds_glShaderSource
#define glStencilFunc melondsds_glStencilFunc
#define glStencilMask melondsds_glStencilMask
#define glStencilOp melondsds_glStencilOp
#define glTexImage2D melondsds_glTexImage2D
#define glTexImage3D melondsds_glTexImage3D
#define glTexParameteri melondsds_glTexParameteri
#define glTexStorage2D melondsds_glTexStorage2D
#define glTexStorage3D melondsds_glTexStorage3D
#define glTexSubImage2D melondsds_glTexSubImage2D
#define glTexSubImage3D melondsds_glTexSubImage3D
#define glUniform1f melondsds_glUniform1f
#define glUniform1i melondsds_glUniform1i
#define glUniform1ui melondsds_glUniform1ui
#define glUniform2f melondsds_glUniform2f
#define glUniform4ui melondsds_glUniform4ui
#define glUniformBlockBinding melondsds_glUniformBlockBinding
#define glUnmapBuffer melondsds_glUnmapBuffer
#define glUseProgram melondsds_glUseProgram
#define glVertexAttribIPointer melondsds_glVertexAttribIPointer
#define glVertexAttribPointer melondsds_glVertexAttribPointer
#define glViewport melondsds_glViewport

#define glBindImageTexture melondsds_glBindImageTexture
#define glDispatchCompute melondsds_glDispatchCompute
#define glDispatchComputeIndirect melondsds_glDispatchComputeIndirect
#define glMemoryBarrier melondsds_glMemoryBarrier
#define glColorMaski melondsds_glColorMaski
#define glTexBuffer melondsds_glTexBuffer
#define glObjectLabel melondsds_glObjectLabel
#define glObjectPtrLabel melondsds_glObjectPtrLabel

#endif

#endif //MELONDS_DS_PLATFORMOGLPRIVATE_H
