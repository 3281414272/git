#pragma once
// FilePicker.h

#include <string>
#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX  // 防止 windows.h 定义 min/max 宏
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <codecvt>
#include <locale>
#endif

// 打开文件对话框（加载）
inline std::string openFileDialog() {
#ifdef _WIN32
    OPENFILENAMEW ofn = { 0 };
    WCHAR szFile[260] = { 0 };

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile) / sizeof(WCHAR);
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileNameW(&ofn)) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        return conv.to_bytes(szFile);
    }
    return ""; // 用户取消
#else
    // 非 Windows 平台：回退到控制台输入
    std::cout << "请输入要加载的文件路径: ";
    std::string path;
    std::getline(std::cin, path);
    return path;
#endif
}

// 保存文件对话框
inline std::string saveFileDialog() {
#ifdef _WIN32
    OPENFILENAMEW ofn = { 0 };
    WCHAR szFile[260] = { 0 };

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile) / sizeof(WCHAR);
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;

    if (GetSaveFileNameW(&ofn)) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        return conv.to_bytes(szFile);
    }
    return ""; // 用户取消
#else
    std::cout << "请输入要保存的文件路径: ";
    std::string path;
    std::getline(std::cin, path);
    return path;
#endif
}
