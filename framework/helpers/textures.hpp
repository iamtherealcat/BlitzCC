#pragma once
#include "render.hpp"
#include <wincodec.h>
#include <algorithm>
#include "../headers/screen.hpp"

namespace studio::dx11 {
struct Textures {
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> images[12];
    bool Load(HINSTANCE instance,Render& device,Screen& assets){
        using Microsoft::WRL::ComPtr;
        ComPtr<IWICImagingFactory> factory;
        if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory))))return false;
        for(int i=2;i<7;i++){
            HRSRC res=FindResourceW(instance,MAKEINTRESOURCEW(201+i),RT_RCDATA);
            if(!res)return false;
            auto data=static_cast<BYTE*>(LockResource(LoadResource(instance,res)));
            const DWORD size=SizeofResource(instance,res);
            ComPtr<IWICStream> stream;
            ComPtr<IWICBitmapDecoder> decoder;
            ComPtr<IWICBitmapFrameDecode> frame;
            ComPtr<IWICFormatConverter> convert;
            if(!data || FAILED(factory->CreateStream(&stream)) ||
               FAILED(stream->InitializeFromMemory(data,size)) ||
               FAILED(factory->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder)) ||
               FAILED(decoder->GetFrame(0,&frame)) || FAILED(factory->CreateFormatConverter(&convert)))return false;
            UINT w=0,h=0;
            if(FAILED(frame->GetSize(&w,&h))||w>4096||h>4096||!w||!h)return false;
            IWICBitmapSource* src=frame.Get();
            if(FAILED(convert->Initialize(src,GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom)))return false;
            std::vector<BYTE> pixels(w*h*4);
            if(FAILED(convert->CopyPixels(nullptr,w*4,UINT(pixels.size()),pixels.data())))return false;
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width=w;desc.Height=h;
            desc.ArraySize=desc.SampleDesc.Count=1;
            desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
            desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
            desc.MipLevels=0;desc.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
            ComPtr<ID3D11Texture2D> texture;
            if(FAILED(device.device->CreateTexture2D(&desc,nullptr,&texture)))return false;
            device.context->UpdateSubresource(texture.Get(),0,nullptr,pixels.data(),4*w,0);
            if(FAILED(device.device->CreateShaderResourceView(texture.Get(),nullptr,&images[i])))return false;
            
            device.context->GenerateMips(images[i].Get());
            assets.images[i]=reinterpret_cast<ImTextureID>(images[i].Get());
        }
        return true;
    }
};
}
