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

#include "glsym_private.h"

#define MDS_SYM(x) { "gl" #x, (void*)&(melondsds_gl##x) }

#ifdef HAVE_OPENGLES

PFNGLACTIVETEXTUREPROC melondsds_glActiveTexture;
PFNGLATTACHSHADERPROC melondsds_glAttachShader;
PFNGLBINDATTRIBLOCATIONPROC melondsds_glBindAttribLocation;
PFNGLBINDBUFFERPROC melondsds_glBindBuffer;
PFNGLBINDBUFFERBASEPROC melondsds_glBindBufferBase;
PFNGLBINDFRAMEBUFFERPROC melondsds_glBindFramebuffer;
PFNGLBINDSAMPLERPROC melondsds_glBindSampler;
PFNGLBINDTEXTUREPROC melondsds_glBindTexture;
PFNGLBINDVERTEXARRAYPROC melondsds_glBindVertexArray;
PFNGLBLENDCOLORPROC melondsds_glBlendColor;
PFNGLBLENDEQUATIONSEPARATEPROC melondsds_glBlendEquationSeparate;
PFNGLBLENDFUNCPROC melondsds_glBlendFunc;
PFNGLBLENDFUNCSEPARATEPROC melondsds_glBlendFuncSeparate;
PFNGLBLITFRAMEBUFFERPROC melondsds_glBlitFramebuffer;
PFNGLBUFFERDATAPROC melondsds_glBufferData;
PFNGLBUFFERSUBDATAPROC melondsds_glBufferSubData;
PFNGLCHECKFRAMEBUFFERSTATUSPROC melondsds_glCheckFramebufferStatus;
PFNGLCLEARPROC melondsds_glClear;
PFNGLCLEARCOLORPROC melondsds_glClearColor;
PFNGLCLEARDEPTHFPROC melondsds_glClearDepthf;
PFNGLCLIENTWAITSYNCPROC melondsds_glClientWaitSync;
PFNGLCOLORMASKPROC melondsds_glColorMask;
PFNGLCOMPILESHADERPROC melondsds_glCompileShader;
PFNGLCREATEPROGRAMPROC melondsds_glCreateProgram;
PFNGLCREATESHADERPROC melondsds_glCreateShader;
PFNGLCULLFACEPROC melondsds_glCullFace;
PFNGLDELETEBUFFERSPROC melondsds_glDeleteBuffers;
PFNGLDELETEFRAMEBUFFERSPROC melondsds_glDeleteFramebuffers;
PFNGLDELETEPROGRAMPROC melondsds_glDeleteProgram;
PFNGLDELETESAMPLERSPROC melondsds_glDeleteSamplers;
PFNGLDELETESHADERPROC melondsds_glDeleteShader;
PFNGLDELETESYNCPROC melondsds_glDeleteSync;
PFNGLDELETETEXTURESPROC melondsds_glDeleteTextures;
PFNGLDELETEVERTEXARRAYSPROC melondsds_glDeleteVertexArrays;
PFNGLDEPTHFUNCPROC melondsds_glDepthFunc;
PFNGLDEPTHMASKPROC melondsds_glDepthMask;
PFNGLDEPTHRANGEFPROC melondsds_glDepthRangef;
PFNGLDETACHSHADERPROC melondsds_glDetachShader;
PFNGLDISABLEPROC melondsds_glDisable;
PFNGLDRAWARRAYSPROC melondsds_glDrawArrays;
PFNGLDRAWBUFFERSPROC melondsds_glDrawBuffers;
PFNGLDRAWELEMENTSPROC melondsds_glDrawElements;
PFNGLENABLEPROC melondsds_glEnable;
PFNGLENABLEVERTEXATTRIBARRAYPROC melondsds_glEnableVertexAttribArray;
PFNGLFENCESYNCPROC melondsds_glFenceSync;
PFNGLFLUSHPROC melondsds_glFlush;
PFNGLFRAMEBUFFERTEXTURE2DPROC melondsds_glFramebufferTexture2D;
PFNGLFRAMEBUFFERTEXTURELAYERPROC melondsds_glFramebufferTextureLayer;
PFNGLFRONTFACEPROC melondsds_glFrontFace;
PFNGLGENBUFFERSPROC melondsds_glGenBuffers;
PFNGLGENFRAMEBUFFERSPROC melondsds_glGenFramebuffers;
PFNGLGENSAMPLERSPROC melondsds_glGenSamplers;
PFNGLGENTEXTURESPROC melondsds_glGenTextures;
PFNGLGENVERTEXARRAYSPROC melondsds_glGenVertexArrays;
PFNGLGETERRORPROC melondsds_glGetError;
PFNGLGETINTEGERVPROC melondsds_glGetIntegerv;
PFNGLGETPROGRAMINFOLOGPROC melondsds_glGetProgramInfoLog;
PFNGLGETPROGRAMIVPROC melondsds_glGetProgramiv;
PFNGLGETSHADERINFOLOGPROC melondsds_glGetShaderInfoLog;
PFNGLGETSHADERIVPROC melondsds_glGetShaderiv;
PFNGLGETSTRINGPROC melondsds_glGetString;
PFNGLGETSTRINGIPROC melondsds_glGetStringi;
PFNGLGETUNIFORMBLOCKINDEXPROC melondsds_glGetUniformBlockIndex;
PFNGLGETUNIFORMLOCATIONPROC melondsds_glGetUniformLocation;
PFNGLISFRAMEBUFFERPROC melondsds_glIsFramebuffer;
PFNGLLINEWIDTHPROC melondsds_glLineWidth;
PFNGLLINKPROGRAMPROC melondsds_glLinkProgram;
PFNGLMAPBUFFERRANGEPROC melondsds_glMapBufferRange;
PFNGLPIXELSTOREIPROC melondsds_glPixelStorei;
PFNGLPOLYGONOFFSETPROC melondsds_glPolygonOffset;
PFNGLREADBUFFERPROC melondsds_glReadBuffer;
PFNGLREADPIXELSPROC melondsds_glReadPixels;
PFNGLSAMPLERPARAMETERIPROC melondsds_glSamplerParameteri;
PFNGLSCISSORPROC melondsds_glScissor;
PFNGLSHADERSOURCEPROC melondsds_glShaderSource;
PFNGLSTENCILFUNCPROC melondsds_glStencilFunc;
PFNGLSTENCILMASKPROC melondsds_glStencilMask;
PFNGLSTENCILOPPROC melondsds_glStencilOp;
PFNGLTEXIMAGE2DPROC melondsds_glTexImage2D;
PFNGLTEXIMAGE3DPROC melondsds_glTexImage3D;
PFNGLTEXPARAMETERIPROC melondsds_glTexParameteri;
PFNGLTEXSTORAGE2DPROC melondsds_glTexStorage2D;
PFNGLTEXSTORAGE3DPROC melondsds_glTexStorage3D;
PFNGLTEXSUBIMAGE2DPROC melondsds_glTexSubImage2D;
PFNGLTEXSUBIMAGE3DPROC melondsds_glTexSubImage3D;
PFNGLUNIFORM1FPROC melondsds_glUniform1f;
PFNGLUNIFORM1IPROC melondsds_glUniform1i;
PFNGLUNIFORM1UIPROC melondsds_glUniform1ui;
PFNGLUNIFORM2FPROC melondsds_glUniform2f;
PFNGLUNIFORM4UIPROC melondsds_glUniform4ui;
PFNGLUNIFORMBLOCKBINDINGPROC melondsds_glUniformBlockBinding;
PFNGLUNMAPBUFFERPROC melondsds_glUnmapBuffer;
PFNGLUSEPROGRAMPROC melondsds_glUseProgram;
PFNGLVERTEXATTRIBIPOINTERPROC melondsds_glVertexAttribIPointer;
PFNGLVERTEXATTRIBPOINTERPROC melondsds_glVertexAttribPointer;
PFNGLVIEWPORTPROC melondsds_glViewport;

PFNGLBINDIMAGETEXTUREPROC melondsds_glBindImageTexture;
PFNGLDISPATCHCOMPUTEPROC melondsds_glDispatchCompute;
PFNGLDISPATCHCOMPUTEINDIRECTPROC melondsds_glDispatchComputeIndirect;
PFNGLMEMORYBARRIERPROC melondsds_glMemoryBarrier;
PFNGLCOLORMASKIPROC melondsds_glColorMaski;
PFNGLTEXBUFFERPROC melondsds_glTexBuffer;
PFNGLOBJECTLABELPROC melondsds_glObjectLabel;
PFNGLOBJECTPTRLABELPROC melondsds_glObjectPtrLabel;

const struct rglgen_sym_map melondsds_gles30_symbol_map[] = {
    MDS_SYM(ActiveTexture),
    MDS_SYM(AttachShader),
    MDS_SYM(BindAttribLocation),
    MDS_SYM(BindBuffer),
    MDS_SYM(BindBufferBase),
    MDS_SYM(BindFramebuffer),
    MDS_SYM(BindSampler),
    MDS_SYM(BindTexture),
    MDS_SYM(BindVertexArray),
    MDS_SYM(BlendColor),
    MDS_SYM(BlendEquationSeparate),
    MDS_SYM(BlendFunc),
    MDS_SYM(BlendFuncSeparate),
    MDS_SYM(BlitFramebuffer),
    MDS_SYM(BufferData),
    MDS_SYM(BufferSubData),
    MDS_SYM(CheckFramebufferStatus),
    MDS_SYM(Clear),
    MDS_SYM(ClearColor),
    MDS_SYM(ClearDepthf),
    MDS_SYM(ClientWaitSync),
    MDS_SYM(ColorMask),
    MDS_SYM(CompileShader),
    MDS_SYM(CreateProgram),
    MDS_SYM(CreateShader),
    MDS_SYM(CullFace),
    MDS_SYM(DeleteBuffers),
    MDS_SYM(DeleteFramebuffers),
    MDS_SYM(DeleteProgram),
    MDS_SYM(DeleteSamplers),
    MDS_SYM(DeleteShader),
    MDS_SYM(DeleteSync),
    MDS_SYM(DeleteTextures),
    MDS_SYM(DeleteVertexArrays),
    MDS_SYM(DepthFunc),
    MDS_SYM(DepthMask),
    MDS_SYM(DepthRangef),
    MDS_SYM(DetachShader),
    MDS_SYM(Disable),
    MDS_SYM(DrawArrays),
    MDS_SYM(DrawBuffers),
    MDS_SYM(DrawElements),
    MDS_SYM(Enable),
    MDS_SYM(EnableVertexAttribArray),
    MDS_SYM(FenceSync),
    MDS_SYM(Flush),
    MDS_SYM(FramebufferTexture2D),
    MDS_SYM(FramebufferTextureLayer),
    MDS_SYM(FrontFace),
    MDS_SYM(GenBuffers),
    MDS_SYM(GenFramebuffers),
    MDS_SYM(GenSamplers),
    MDS_SYM(GenTextures),
    MDS_SYM(GenVertexArrays),
    MDS_SYM(GetError),
    MDS_SYM(GetIntegerv),
    MDS_SYM(GetProgramInfoLog),
    MDS_SYM(GetProgramiv),
    MDS_SYM(GetShaderInfoLog),
    MDS_SYM(GetShaderiv),
    MDS_SYM(GetString),
    MDS_SYM(GetStringi),
    MDS_SYM(GetUniformBlockIndex),
    MDS_SYM(GetUniformLocation),
    MDS_SYM(IsFramebuffer),
    MDS_SYM(LineWidth),
    MDS_SYM(LinkProgram),
    MDS_SYM(MapBufferRange),
    MDS_SYM(PixelStorei),
    MDS_SYM(PolygonOffset),
    MDS_SYM(ReadBuffer),
    MDS_SYM(ReadPixels),
    MDS_SYM(SamplerParameteri),
    MDS_SYM(Scissor),
    MDS_SYM(ShaderSource),
    MDS_SYM(StencilFunc),
    MDS_SYM(StencilMask),
    MDS_SYM(StencilOp),
    MDS_SYM(TexImage2D),
    MDS_SYM(TexImage3D),
    MDS_SYM(TexParameteri),
    MDS_SYM(TexStorage2D),
    MDS_SYM(TexStorage3D),
    MDS_SYM(TexSubImage2D),
    MDS_SYM(TexSubImage3D),
    MDS_SYM(Uniform1f),
    MDS_SYM(Uniform1i),
    MDS_SYM(Uniform1ui),
    MDS_SYM(Uniform2f),
    MDS_SYM(Uniform4ui),
    MDS_SYM(UniformBlockBinding),
    MDS_SYM(UnmapBuffer),
    MDS_SYM(UseProgram),
    MDS_SYM(VertexAttribIPointer),
    MDS_SYM(VertexAttribPointer),
    MDS_SYM(Viewport),
    { nullptr, nullptr },
};

const struct rglgen_sym_map melondsds_gles31_32_symbol_map[] = {
    MDS_SYM(BindImageTexture),
    MDS_SYM(DispatchCompute),
    MDS_SYM(DispatchComputeIndirect),
    MDS_SYM(MemoryBarrier),
    MDS_SYM(ColorMaski),
    MDS_SYM(TexBuffer),
    MDS_SYM(ObjectLabel),
    MDS_SYM(ObjectPtrLabel),
    { nullptr, nullptr },
};

#endif

#if defined(HAVE_OPENGL) && !defined(HAVE_OPENGLES)

MDSGLSYMGLBINDTEXTUREPROC melondsds_glBindTexture;
MDSGLSYMGLBLENDFUNCPROC melondsds_glBlendFunc;
MDSGLSYMGLCLEARPROC melondsds_glClear;
MDSGLSYMGLCLEARCOLORPROC melondsds_glClearColor;
MDSGLSYMGLCLEARDEPTHPROC melondsds_glClearDepth;
MDSGLSYMGLCOLORMASKPROC melondsds_glColorMask;
MDSGLSYMGLCULLFACEPROC melondsds_glCullFace;
MDSGLSYMGLDELETETEXTURESPROC melondsds_glDeleteTextures;
MDSGLSYMGLDEPTHFUNCPROC melondsds_glDepthFunc;
MDSGLSYMGLDEPTHMASKPROC melondsds_glDepthMask;
MDSGLSYMGLDEPTHRANGEPROC melondsds_glDepthRange;
MDSGLSYMGLDISABLEPROC melondsds_glDisable;
MDSGLSYMGLDRAWARRAYSPROC melondsds_glDrawArrays;
MDSGLSYMGLDRAWBUFFERPROC melondsds_glDrawBuffer;
MDSGLSYMGLDRAWELEMENTSPROC melondsds_glDrawElements;
MDSGLSYMGLENABLEPROC melondsds_glEnable;
MDSGLSYMGLFLUSHPROC melondsds_glFlush;
MDSGLSYMGLFRONTFACEPROC melondsds_glFrontFace;
MDSGLSYMGLGENTEXTURESPROC melondsds_glGenTextures;
MDSGLSYMGLGETERRORPROC melondsds_glGetError;
MDSGLSYMGLGETINTEGERVPROC melondsds_glGetIntegerv;
MDSGLSYMGLGETSTRINGPROC melondsds_glGetString;
MDSGLSYMGLGETTEXIMAGEPROC melondsds_glGetTexImage;
MDSGLSYMGLLINEWIDTHPROC melondsds_glLineWidth;
MDSGLSYMGLPIXELSTOREIPROC melondsds_glPixelStorei;
MDSGLSYMGLPOLYGONMODEPROC melondsds_glPolygonMode;
MDSGLSYMGLPOLYGONOFFSETPROC melondsds_glPolygonOffset;
MDSGLSYMGLREADBUFFERPROC melondsds_glReadBuffer;
MDSGLSYMGLREADPIXELSPROC melondsds_glReadPixels;
MDSGLSYMGLSCISSORPROC melondsds_glScissor;
MDSGLSYMGLSTENCILFUNCPROC melondsds_glStencilFunc;
MDSGLSYMGLSTENCILMASKPROC melondsds_glStencilMask;
MDSGLSYMGLSTENCILOPPROC melondsds_glStencilOp;
MDSGLSYMGLTEXIMAGE2DPROC melondsds_glTexImage2D;
MDSGLSYMGLTEXPARAMETERIPROC melondsds_glTexParameteri;
MDSGLSYMGLTEXSUBIMAGE2DPROC melondsds_glTexSubImage2D;
MDSGLSYMGLVIEWPORTPROC melondsds_glViewport;

const struct rglgen_sym_map melondsds_base_gl_symbol_map[] = {
    MDS_SYM(BindTexture),
    MDS_SYM(BlendFunc),
    MDS_SYM(Clear),
    MDS_SYM(ClearColor),
    MDS_SYM(ColorMask),
    MDS_SYM(CullFace),
    MDS_SYM(DeleteTextures),
    MDS_SYM(DepthFunc),
    MDS_SYM(DepthMask),
    MDS_SYM(Disable),
    MDS_SYM(DrawArrays),
    MDS_SYM(DrawElements),
    MDS_SYM(Enable),
    MDS_SYM(Flush),
    MDS_SYM(FrontFace),
    MDS_SYM(GenTextures),
    MDS_SYM(GetError),
    MDS_SYM(GetIntegerv),
    MDS_SYM(GetString),
    MDS_SYM(LineWidth),
    MDS_SYM(PixelStorei),
    MDS_SYM(PolygonOffset),
    MDS_SYM(ReadBuffer),
    MDS_SYM(ReadPixels),
    MDS_SYM(Scissor),
    MDS_SYM(StencilFunc),
    MDS_SYM(StencilMask),
    MDS_SYM(StencilOp),
    MDS_SYM(TexImage2D),
    MDS_SYM(TexParameteri),
    MDS_SYM(TexSubImage2D),
    MDS_SYM(Viewport),
    { nullptr, nullptr },
};

const struct rglgen_sym_map melondsds_desktop_gl_symbol_map[] = {
    MDS_SYM(ClearDepth),
    MDS_SYM(DepthRange),
    MDS_SYM(DrawBuffer),
    MDS_SYM(GetTexImage),
    MDS_SYM(PolygonMode),
    { nullptr, nullptr },
};
#endif
