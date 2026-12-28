/*
 * PROJECT:     ReactOS api tests
 * LICENSE:     MIT (https://spdx.org/licenses/MIT)
 * PURPOSE:     Tests for Shell Image List
 * COPYRIGHT:   Copyright 2026 Whindmar Saksit <whindsaks@proton.me>
 */

#include "shelltest.h"
#include <shellutils.h>
#include <undocshell.h> // FIXME: SHGetImageList is documented

#ifndef SHIL_JUMBO
#define SHIL_JUMBO 4
#endif
static const IID IID_IImageListSdkHack = { 0x46eb5926, 0x582e, 0x4017, { 0x9f,0xdf,0xe8,0x99,0x8d,0xaa,0x9,0x50} };

static HIMAGELIST GetList(int iImageList)
{
    IUnknown *pIL = NULL;
    HRESULT hr = SHGetImageList(iImageList, IID_IImageListSdkHack, (void**)&pIL);
    return SUCCEEDED(hr) ? (HIMAGELIST)pIL : NULL;
}

static HRESULT VerifyList(int iImageList)
{
    IUnknown *pIL = NULL;
    HRESULT hr = SHGetImageList(iImageList, IID_IImageListSdkHack, (void**)&pIL);
    return SUCCEEDED(hr) ? (pIL ? S_OK : E_UNEXPECTED) : hr;
}

static void TestListCount()
{
    int first = 0, last = GetNTVersion() >= _WIN32_WINNT_VISTA ? SHIL_JUMBO : SHIL_SYSSMALL;
    if (GetNTVersion() >= _WIN32_WINNT_WIN8)
    {
        first = -1;
    }
    if (GetNTVersion() >= _WIN32_WINNT_WIN10)
    {
        first = -1;
        last = SHIL_JUMBO + 1;
    }

    for (int i = first; i <= last; i++)
    {
        ok(VerifyList(i) == S_OK, "List %d failed\n", i);
    }
    ok(FAILED(VerifyList(first - 1)), "Invalid list id\n");
    ok(FAILED(VerifyList(last + 1)), "Invalid list id\n");

    if (HIMAGELIST hIL = GetList(-1))
    {
        void *vtblspecial = *(void**)hIL;
        void *vtblnormal_32 = (hIL = GetList(SHIL_LARGE)) ? *(void**)hIL : NULL;
        void *vtblnormal_16 = (hIL = GetList(SHIL_SMALL)) ? *(void**)hIL : NULL;
        ok(vtblnormal_32 == vtblnormal_16 && vtblnormal_32, "Normal lists share implementation\n");
        ok(vtblspecial != vtblnormal_32, "The special list is a different implementation\n");
    }
}

START_TEST(ShellImageList)
{
    CCoInit init;
    if (FAILED(init.hr))
    {
        skip("CoInitialize failed, hr=0x%lx\n", init.hr);
        return;
    }

    TestListCount();
}
