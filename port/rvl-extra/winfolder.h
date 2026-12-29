/* The folder and file choosers on Windows. Folders: the Explorer window with an address bar and a "Folder:" field, where
   a path can be typed or pasted, so that hidden folders such as AppData are in reach (the old
   SHBrowseForFolder tree shows only what Explorer shows). Returns "" when cancelled. */
#ifndef FE10_WINFOLDER_H
#define FE10_WINFOLDER_H
#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#include <shobjidl.h>
#include <cstdio>
#include <string>

/* files: several of them, one path per line, only those with this extension ("*.checkpoint") */
inline std::string fe10_win_pick(const char* title, const wchar_t* files) {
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
        d->SetOptions(o | (files ? FOS_ALLOWMULTISELECT | FOS_FILEMUSTEXIST : FOS_PICKFOLDERS) | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST |
                      FOS_NOCHANGEDIR);
        const COMDLG_FILTERSPEC kind = {files, files};
        if (files) d->SetFileTypes(1, &kind);
        IShellItemArray* all = nullptr;
        DWORD n = 0;
        hr = d->Show(nullptr);
        if (SUCCEEDED(hr)) hr = d->GetResults(&all);
        if (SUCCEEDED(hr)) hr = all->GetCount(&n);
        for (DWORD i = 0; SUCCEEDED(hr) && i < n; i++) {
            IShellItem* it = nullptr;
            wchar_t* w = nullptr;
            hr = all->GetItemAt(i, &it);
            if (SUCCEEDED(hr)) hr = it->GetDisplayName(SIGDN_FILESYSPATH, &w);
            if (SUCCEEDED(hr)) {
                const int len = WideCharToMultiByte(CP_ACP, 0, w, -1, nullptr, 0, nullptr, nullptr);
                if (len > 1) {
                    std::string one((size_t)len, 0);
                    WideCharToMultiByte(CP_ACP, 0, w, -1, &one[0], len, nullptr, nullptr);
                    one.resize((size_t)len - 1);
                    out += (out.empty() ? "" : "\n") + one;
                }
                CoTaskMemFree(w);
            }
            if (it) it->Release();
        }
        if (all) all->Release();
        d->Release();
    }
    if (FAILED(hr) && hr != HRESULT_FROM_WIN32(ERROR_CANCELLED))
        fprintf(stderr, "fe10: folder dialog failed (0x%08lx)\n", (unsigned long)hr);
    if (SUCCEEDED(init)) CoUninitialize();
    return out;
}
inline std::string fe10_win_pick_folder(const char* title) { return fe10_win_pick(title, nullptr); }

/* The chooser for one file, to open or to save. filter as in OPENFILENAME ("Name\0*.ext\0...\0"), defName:
   the name offered for saving. Returns "" when cancelled, or after a message when the dialog failed. */
inline std::string fe10_win_pick_file(bool save, const char* title, const char* filter, const char* defName = "") {
    HMODULE cd = LoadLibraryA("comdlg32.dll");
    using DlgFn = BOOL(WINAPI*)(LPOPENFILENAMEA);
    using ErrFn = DWORD(WINAPI*)(void);
    auto dlg = cd ? (DlgFn)GetProcAddress(cd, save ? "GetSaveFileNameA" : "GetOpenFileNameA") : nullptr;
    auto err = cd ? (ErrFn)GetProcAddress(cd, "CommDlgExtendedError") : nullptr;
    if (!dlg) {
        fprintf(stderr, "fe10: no file dialog (comdlg32.dll)\n");
        return "";
    }
    /* the longest path Windows has, in UTF-8: with MAX_PATH bytes about 87 Japanese characters were the end */
    std::string file(32768 * 3, '\0');
    snprintf(&file[0], file.size(), "%s", defName);
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = &file[0];
    ofn.nMaxFile = (DWORD)file.size();
    ofn.lpstrTitle = title;
    ofn.Flags = (save ? OFN_OVERWRITEPROMPT : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST)) | OFN_NOCHANGEDIR;
    if (dlg(&ofn)) return std::string(file.c_str());
    if (const DWORD e = err ? err() : 0) {   /* 0: cancelled */
        fprintf(stderr, "fe10: file dialog failed (0x%04lx)\n", (unsigned long)e);
        char msg[256];
        if (e == 0x3003)   /* FNERR_BUFFERTOOSMALL */
            snprintf(msg, sizeof msg, "The path of this file is too long.\n\nMove the file to a folder with a shorter path and try again.");
        else
            snprintf(msg, sizeof msg, "The window for choosing a file could not be used (error 0x%04lx).\n\nPlease try again.", (unsigned long)e);
        MessageBoxA(nullptr, msg, "Radiant Dawn", MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
    }
    return "";
}
#endif
#endif
