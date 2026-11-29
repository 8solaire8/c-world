#ifndef WIN32_RENDER_H
#define WIN32_RENDER_H


typedef struct W32_Render W32_Render;
struct W32_Render
{
    Window window;
    
    ID3D11DeviceContext *ctx;
    ID3D11RenderTargetView *rtv;
    
    ID3D11Texture2D *bb;
    
    ID3D11InputLayout *il;
    ID3D11Device *dev;
    IDXGISwapChain *sc;
    
    ID3D11VertexShader *vs;
    ID3D11PixelShader *ps;
    
    ID3D11Buffer *vb;
    ID3D11Buffer *ib;
    
};

#endif //WIN32_RENDER_H

