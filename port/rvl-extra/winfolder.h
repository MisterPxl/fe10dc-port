/* The folder chooser on Windows: the Explorer window with an address bar and a "Folder:" field, where
   a path can be typed or pasted, so that hidden folders such as AppData are in reach (the old
   SHBrowseForFolder tree shows only what Explorer shows). Returns "" when cancelled. */
#ifndef FE10_WINFOLDER_H
#define FE10_WINFOLDER_H
#ifdef _WIN32
#include <windows.h>
#include <shobjidl.h>
#include <cstdio>
#include <string>

inline std::string fe10_win_pick_folder(const char* title) {
    std::string out;
    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    IFileOpenDialog* d = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(FileOpenDialog), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&d));
    if (SUCCEEDED(hr)) {
        wchar_t t[512] = L"";
        MultiByteToWideChar(CP_ACP, 0, title, -1, t, 511);   /* CP_ACP is UTF-8 here (manifest) */
        d->SetTitle(t);
        DWORD o = 0;
        d->GetOptions(&o);
        d->SetOptions(o | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR);
        IShellItem* it = nullptr;
        hr = d->Show(nullptr);
        if (SUCCEEDED(hr)) hr = d->GetResult(&it);
        if (SUCCEEDED(hr)) {
            wchar_t* w = nullptr;
            hr = it->GetDisplayName(SIGDN_FILESYSPATH, &w);
            if (SUCCEEDED(hr)) {
                const int n = WideCharToMultiByte(CP_ACP, 0, w, -1, nullptr, 0, nullptr, nullptr);
                if (n > 1) {
                    out.resize((size_t)n);
                    WideCharToMultiByte(CP_ACP, 0, w, -1, &out[0], n, nullptr, nullptr);
                    out.resize((size_t)n - 1);
                }
                CoTaskMemFree(w);
            }
            it->Release();
        }
        d->Release();
    }
    if (FAILED(hr) && hr != HRESULT_FROM_WIN32(ERROR_CANCELLED))
        fprintf(stderr, "fe10: folder dialog failed (0x%08lx)\n", (unsigned long)hr);
    if (SUCCEEDED(init)) CoUninitialize();
    return out;
}
#endif
#endif
