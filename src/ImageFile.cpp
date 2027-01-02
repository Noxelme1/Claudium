#include "ImageFile.hpp"
#ifdef _WIN32
// The game cannot read WebP on Windows, the system can.
#include <wincodec.h>
#include <wrl/client.h>
#pragma comment(lib, "windowscodecs")
#pragma comment(lib, "ole32")

deco::Picture readPicture(std::span<uint8_t const> file) {
    using Microsoft::WRL::ComPtr;
    bool init = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    auto p = [&]() -> deco::Picture {
        ComPtr<IWICImagingFactory> factory; ComPtr<IWICStream> stream; ComPtr<IWICBitmapDecoder> decoder; ComPtr<IWICBitmapFrameDecode> frame; ComPtr<IWICBitmapSource> source;
        UINT w = 0, h = 0;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) || FAILED(factory->CreateStream(&stream))
            || FAILED(stream->InitializeFromMemory(const_cast<BYTE*>(file.data()), DWORD(file.size()))) || FAILED(factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnDemand, &decoder))
            || FAILED(decoder->GetFrame(0, &frame)) || FAILED(WICConvertBitmapSource(GUID_WICPixelFormat32bppRGBA, frame.Get(), &source)) || FAILED(source->GetSize(&w, &h))
            || !w || !h || uint64_t(w) * h > 200'000'000) return {};
        deco::Picture out {int(w), int(h), std::vector<uint8_t>(size_t(w) * h * 4)};
        if (FAILED(source->CopyPixels(nullptr, w * 4, UINT(out.rgba.size()), out.rgba.data()))) return {};
        return out;
    }();
    if (init) CoUninitialize();
    return p;
}
#else
#include <Geode/Geode.hpp>

deco::Picture readPicture(std::span<uint8_t const> file) {
    using cocos2d::CCImage;
    auto starts = [&](size_t at, std::string_view s) { return file.size() >= at + s.size() && std::equal(s.begin(), s.end(), file.begin() + at, [](char a, uint8_t b) { return uint8_t(a) == b; }); };
    auto format = starts(0, "\x89PNG") ? CCImage::kFmtPng : starts(0, "\xff\xd8") ? CCImage::kFmtJpg : starts(8, "WEBP") ? CCImage::kFmtWebp : CCImage::kFmtUnKnown;
    geode::Ref<CCImage> image = new CCImage(); image->release();
    if (format == CCImage::kFmtUnKnown || !image->initWithImageData(const_cast<uint8_t*>(file.data()), int(file.size()), format) || !image->getData()) return {};
    deco::Picture out {image->getWidth(), image->getHeight(), {}}; size_t n = size_t(out.w) * out.h; int step = image->hasAlpha() ? 4 : 3; out.rgba.resize(n * 4);
    for (size_t i = 0; i < n; i++) {
        auto q = image->getData() + i * step; auto o = &out.rgba[i * 4]; int a = o[3] = step == 4 ? q[3] : 255;
        for (int c = 0; c < 3; c++) o[c] = image->isPremultipliedAlpha() && a ? uint8_t(std::min(255, q[c] * 255 / a)) : q[c];
    }
    return out;
}
#endif
