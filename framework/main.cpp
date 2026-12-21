#include "headers/screen.hpp"
#include "helpers/model.hpp"
#include "tests/replay.hpp"
#include "data/oni_dx11.hpp"

#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <windows.h>
#include <filesystem>
#include <chrono>
#include <fstream>
#include <string>
#include <string_view>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
namespace {
using namespace studio;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd, msg, wp, lp))
        return 1;
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

Fonts LoadFonts(HINSTANCE instance) {
    Fonts fonts{};
    auto *atlas = ImGui::GetIO().Fonts;
    static const ImWchar alphabet[]{0x20, 0x17f, 0x400, 0x52f, 0};
    static const ImWchar symbols[]{0xf000, 0xf8ff, 0};
    for (int i = 0; i < 5; ++i) {
        HRSRC info = FindResourceW(instance, MAKEINTRESOURCEW(101 + i), RT_RCDATA);
        if (!info)
            return {};
        const auto size = SizeofResource(instance, info);
        auto *bytes = LockResource(LoadResource(instance, info));
        if (!bytes)
            return {};
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;
        cfg.OversampleH = 3;
        cfg.OversampleV = 2;
        cfg.RasterizerMultiply = i == 3 ? 1.f : 1.03f;
        fonts[i] = atlas->AddFontFromMemoryTTF(bytes, static_cast<int>(size),
                                               i >= 3   ? 21.f
                                               : i == 2 ? 36.f
                                               : i == 1 ? 24.f
                                                        : 16.f,
                                               &cfg, i >= 3 ? symbols : alphabet);
    }
    return fonts;
}

int Run(HINSTANCE instance, std::wstring_view mode) {
    bool replay = mode == L"--replay", capture = mode == L"--capture", smoke = mode == L"--smoke";
    bool inputs = mode == L"--input-test";
    bool compare = mode == L"--compare";
    bool windowTest = mode == L"--window-test";
    bool test = replay || capture || smoke || inputs || compare;
    std::ifstream times;
    if (compare) {
        times.open("work/clock.txt");
        if (!times)
            return 14;
    }
    float previous = 0;
    tests::Route route;
    float scale = 1.f;
    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"BlitzCCPreview";
    if (!RegisterClassExW(&wc))
        return 1;
    HWND hwnd = CreateWindowExW(
        test ? 0 : WS_EX_NOREDIRECTIONBITMAP, wc.lpszClassName, L"BlitzCC",
        WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU, (GetSystemMetrics(SM_CXSCREEN) - W) / 2,
        (GetSystemMetrics(SM_CYSCREEN) - H) / 2 - Top / 2, Stage, H, nullptr, nullptr, instance, nullptr);
    if (!hwnd)
        return 1;
    dx11::Render render;
    if (!render.Init(hwnd, !test))
        return 2;
    ImGui::CreateContext();
    auto &io = ImGui::GetIO();
    io.IniFilename = io.LogFilename = nullptr;
    auto fonts = LoadFonts(instance);
    if (!fonts[4])
        return 3;
    if (!ImGui_ImplWin32_Init(hwnd) || !ImGui_ImplDX11_Init(render.device.Get(), render.context.Get()))
        return 4;
    Screen menu(fonts);
    dx11::Textures textures;
    if (!textures.Load(instance, render, menu))
        return 5;
    dx11::Model model;
    if (!model.Load(instance, render, textures, menu))
        return 9;
    oni_profile::Texture avatar;
    if (!avatar.load(render.device.Get()))
        return 5;
    std::ofstream trace;
    if (inputs) {
        std::filesystem::create_directories("work");
        trace.open("work/input.csv");
        trace << "frame,tab,sub,actions,open,held,page,theme,scale,vertices,scroll,moved,dark,mode\n";
    }
    bool running = true, moving = false;
    POINT offset{};
    int status = 0, baseline = 0;
    if (capture)
        std::filesystem::create_directories("work/previews");
    for (int i = 0; running && !menu.close && (!test || i < 100000); ++i) {
        float time = i / 60.f;
        if (compare) {
            if (!(times >> time))
                break;
        } else if (test && i >= tests::endFrame + (inputs ? 65 : 0))
            break;
        if (windowTest && i == 14)
            break;
        if (!test && !render.Wait()) {
            status = 8;
            break;
        }
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                running = false;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!running)
            break;
        if (!test && IsIconic(hwnd)) {
            WaitMessage();
            continue;
        }
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        if (test) {
            io.DeltaTime = i ? std::max(.0001f, time - previous) : 1.f / 60;
            previous = time;
            menu.referenceTime = time >= 214.2f ? time - 4.5f : time;
            io.MouseDrawCursor = replay;
            io.ConfigInputTrickleEventQueue = false;
            io.ClearEventsQueue();
            io.AddFocusEvent(true);
            if (compare) {
                if (!tests::reference(menu, times, io))
                    return 16;
            } else if (inputs && i >= tests::endFrame)
                tests::interrupt(menu, io, i - tests::endFrame);
            else
                route.step(menu, io, time);
        }
        if (!test) {
            if (io.KeyCtrl && io.MouseWheel != 0)
                menu.zoom = std::clamp(menu.zoom + io.MouseWheel * .05f, .598f, 1.35f);
            if (windowTest) {
                if (i == 2)
                    menu.zoom = .598f;
                if (i == 5) {
                    menu.change(1);
                    menu.zoom = 1.35f;
                }
                if (i == 9) {
                    menu.change(2);
                    menu.zoom = 1;
                }
                if (i == 11)
                    menu.show(23, 3, 970, 315, 400, 250, "Chams");
            }
            if (fabsf(menu.zoom - scale) > .001f && !io.MouseDown[0]) {
                scale = menu.zoom;
                int width = int(Stage * scale + .5f), height = int(H * scale + .5f);
                SetWindowPos(hwnd, nullptr, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                if (!render.Resize(width, height))
                    return 18;
            }
            io.DisplaySize = {float(Stage), float(H)};
            io.DisplayFramebufferScale = {1, 1};
            if (scale != 1 && ImGui::IsMousePosValid()) {
                POINT cursor{};
                GetCursorPos(&cursor);
                ScreenToClient(hwnd, &cursor);
                ImVec2 mouse(float(cursor.x), float(cursor.y));
                io.AddMousePosEvent(mouse.x / scale, mouse.y / scale);
                io.ConfigInputTrickleEventQueue = false;
            }
        }
        ImGui::NewFrame();
        if (!test && !windowTest && i && GetForegroundWindow() != hwnd)
            menu.open = -1;
        menu.draw();
        if (!test) {
            static int prevTop = -1, prevWidth = -1, prevPop = -1, prevHud = -2;
            int y = (menu.hud >= 0 || menu.mode == 1) ? 0 : int(Top * scale);
            int width = int(Stage * scale + .5f);
            int pop = menu.last >= 0 ? menu.last : -1;
            if (y != prevTop || prevWidth != width || pop != prevPop || prevHud != menu.hud) {
                prevHud = menu.hud;
                prevPop = pop;
                auto region = CreateRectRgn(0, menu.hud >= 0 ? 0 : int(Top * scale), int(W * scale + .5f),
                                            int(H * scale + .5f));
                if (menu.mode == 1 && menu.hud < 0) {
                    auto extra = CreateRectRgn(int(92 * scale), 0, int(502 * scale), int((Top + 10) * scale));
                    CombineRgn(region, region, extra, RGN_OR);
                    DeleteObject(extra);
                }
                if (pop >= 0) {
                    auto &p = menu.popover;
                    auto expand = CreateRectRgn(int((p.x - 14) * scale), int((p.y - 14) * scale),
                                                int((p.x + p.w + 14) * scale),
                                                int((p.y + p.h + (pop == 23 ? 220 : 14)) * scale));
                    CombineRgn(region, region, expand, RGN_OR);
                    DeleteObject(expand);
                }
                if (!SetWindowRgn(hwnd, region, TRUE))
                    DeleteObject(region);
                prevTop = y;
                prevWidth = width;
            }
        }
        if (inputs) {
            if (i == tests::endFrame + 24)
                baseline = menu.actions;
            if (i == tests::endFrame + 62 && (menu.actions != baseline + 2 || !tests::passed(menu))) {
                status = 19;
                break;
            }
            float scroll = 0, moved = 0;
            for (float q : menu.scroll)
                scroll += q;
            for (int j = 0; j < 20; j++)
                moved += fabsf(menu.posX[j]) + fabsf(menu.posY[j]);
            trace << i << ',' << menu.tab << ',' << menu.sub << ',' << menu.actions << ',' << menu.open << ','
                  << menu.held << ',' << menu.transition() << ',' << menu.accent << ',' << menu.zoom << ','
                  << menu.dl->VtxBuffer.Size << ',' << scroll << ',' << moved << ',' << (!menu.day) << ','
                  << menu.mode << '\n';
        }
        ImGui::Render();
        if ((menu.mode == 1 && (menu.tab == 2 || menu.tab == 6)) || (menu.mode == 2 && menu.tab == 1)) {
            model.Draw(menu.yaw);
        }
        // This backend predates support for DisplayFramebufferScale. Convert once, including clip rectangles.
        if (!test && scale != 1.f) {
            ImDrawData *data = ImGui::GetDrawData();
            data->DisplaySize = {roundf(Stage * scale), roundf(H * scale)};
            data->ScaleClipRects({scale, scale});
            for (int j = 0; j < data->CmdListsCount; ++j) {
                for (auto &v : data->CmdLists[j]->VtxBuffer) {
                    v.pos.x *= scale;
                    v.pos.y *= scale;
                }
            }
        }
        if (test) {
            if (!compare && !tests::check(menu, i)) {
                status = 10000 + i;
                break;
            }
            if (replay || compare) {
                render.Draw();
                if (compare && menu.hud >= 0
                        ? !render.Capture(menu.hud == 2 ? 696 : 30, menu.hud == 2 ? 10 : 31,
                                          menu.hud == 2   ? 372
                                          : menu.hud == 1 ? 404
                                                          : 414,
                                          menu.hud == 2 ? 215 : 51)
                        : !render.Capture(0, compare && menu.mode != 1 ? 210 : 0, compare ? W : Stage,
                                          compare && menu.mode != 1 ? 680 : H)) {
                    status = 6;
                    break;
                }
            } else if (capture || smoke) {
                if (i % 60 == 30 || i == 0) {
                    render.Draw();
                    if (capture && !render.Capture(0, 0, Stage, H,
                                                   std::filesystem::path("work/previews") /
                                                       (std::to_string(i) + ".png")))
                        status = 7;
                }
            }
        } else {
            if (menu.mini) {
                ShowWindow(hwnd, SW_MINIMIZE);
                menu.mini = false;
            }
            if (menu.drag) {
                RECT rect{};
                GetWindowRect(hwnd, &rect);
                GetCursorPos(&offset);
                offset.x -= rect.left;
                offset.y -= rect.top;
                moving = true;
            }
            if (!io.MouseDown[0])
                moving = false;
            if (moving) {
                POINT p{};
                GetCursorPos(&p);
                SetWindowPos(hwnd, nullptr, p.x - offset.x, p.y - offset.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }

            render.Draw();
            if (!render.Present()) {
                status = 8;
                break;
            }
            if (!i && !windowTest)
                ShowWindow(hwnd, SW_SHOW);
        }
    }
    if (test && !compare && !status && (menu.actions < 3 || menu.close))
        status = 17;
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    if (IsWindow(hwnd))
        DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName, instance);
    return status;
}
} // namespace
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR args, int) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 1;
    int result = Run(instance, args);
    CoUninitialize();
    return result;
}
