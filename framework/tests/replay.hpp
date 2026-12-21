#pragma once
#include "../headers/screen.hpp"
#include <istream>
namespace tests {
using namespace studio;
constexpr int endFrame = 60 * 33;
inline bool check(Screen &m, int) {
    return m.tab >= 0 && m.tab < 8 && m.dl->VtxBuffer.Size > 400 && std::isfinite(m.zoom) &&
           std::isfinite(m.yaw);
}
inline bool passed(Screen &m) {
    return m.profiles.size() == 6 && m.profiles.back().name == "Night" && m.profiles[0].data.count(12601) &&
           m.profiles[0].data.at(12601).on && m.visited[0] == 255 && (m.visited[1] & 6) == 6 &&
           (m.visited[2] & 32) && (m.popups & 15) == 15 && m.scroll[9] > 200 && m.scroll[29] > 40;
}
inline void interrupt(Screen &m, ImGuiIO &io, int n) {
    if (!n) {
        m.change(0);
        m.hud = -1;
        m.goal[2] = m.scroll[2] = 0;
    }
    io.AddMousePosEvent(610, Top + 104);
    io.AddMouseButtonEvent(0, n == 25 || n == 30);
}
struct Route {
    struct Event {
        float t, x, y;
        int kind = 1;
    };
    int idx = 0;
    float up = -1;
    void step(Screen &m, ImGuiIO &io, float t) {
        static const Event path[] = {
            {0, 721, 332, 0},       {.7f, 611, 104},       {1.15f, 612, 105},     {1.73f, 524, 332, 2},
            {2.4f, 608, 332, 3},    {3, 968, 105},         {3.39f, 1250, 186},    {3.94f, 1161, 356},
            {4.65f, 790, 406},      {5, 119, 78},          {5.45f, 97, 128},      {5.95f, 80, 229},
            {6.55f, 610, 104},      {7.11f, 953, 221},     {7.64f, 461, 190},     {8.12f, 531, 322},
            {8.71f, 504, 394},      {9.25f, 101, 278},     {9.72f, 93, 331},      {10.24f, 102, 379},
            {10.86f, 83, 576},      {11.36f, 532, 479},    {11.94f, 362, 478},    {12.4f, 83, 635},
            {13, 569, 104},         {13.6f, 933, 223},     {14.25f, 432, 192},    {14.75f, 513, 216},
            {15.32f, 568, 290},     {15.82f, 382, 344},    {16.34f, 518, 300, 2}, {16.94f, 596, 300, 3},
            {17.35f, 478, 323, -5}, {18.1f, 569, 196},     {18.74f, 439, 171},    {19.25f, 76, 176},
            {19.91f, 966, 453, 2},  {20.55f, 716, 443, 3}, {21.12f, 565, 151},    {21.78f, 903, 230},
            {22.15f, 754, 323},     {22.72f, 361, 322},    {23.18f, 96, 639},     {23.91f, 996, 221},
            {24.48f, 749, 402, -2}, {25.15f, 901, 308, 0}, {25.73f, 973, 35},     {26.18f, 472, 180},
            {27.28f, 611, 237},     {27.98f, 700, 221, 0}, {28.41f, 676, 233, 4}, {29.57f, 671, 242, 4},
            {30.72f, 738, 237, 4},  {32.28f, 621, 212, 4}, {34, 620, 130, 0}};
        while (idx + 1 < int(std::size(path)) && t >= path[idx + 1].t) {
            auto p = path[++idx];
            if (p.kind < 0)
                io.AddMouseWheelEvent(0, float(p.kind));
            if (p.kind == 1 || p.kind == 2)
                up = p.kind == 1 ? t + .071f : path[idx + 1].t + .032f;
        }
        auto p = path[idx], q = path[idx + 1];
        float k = smooth((t - p.t - .085f) / (q.t - p.t - .12f));
        io.AddMousePosEvent(p.x + k * (q.x - p.x),
                            Top + p.y + (q.y - p.y) * k +
                                sin(k * 3.14159f) *
                                    ((idx % 2 ? 1 : -1) * std::min(24.f, fabsf(p.x - q.x) * .04f)));
        int f = int(t * 60 + .5f);
        if (f >= 1584 && f < 1614 && f % 6 == 0)
            io.AddInputCharacter("Night"[(f - 1584) / 6]);
        io.AddKeyEvent(ImGuiKey_F8, p.kind == 4 && t - p.t < .075f);
        io.AddMouseButtonEvent(0, t < up);
    }
};
inline bool reference(Screen &m, std::istream &f, ImGuiIO &io) {
    int version, tab, pop, a, tr, r, reset;
    float scroll;
    if (!(f >> version >> reset >> tab >> scroll >> pop >> a >> tr >> r))
        return false;
    io.AddMousePosEvent(-200, -200);
    m.compare = true;
    m.hud = version > 2 ? version - 3 : -1;
    if (version <= 2 && version != m.mode)
        m.change(version);
    m.go(tab);
    if (reset) {
        m.pageStart = -1;
        m.open = m.last = -1;
        for (int j = 0; j < 8; j++)
            m.anim[j] = tab == j;
    }
    int i = tab + 8 * m.mode;
    m.scroll[i] = m.goal[i] = scroll;
    int mask = 0;
    float hue = 0;
    if (!(f >> mask >> hue))
        return false;
    if (version == 0) {
        m.state(23).on = mask & 1;
        m.state(14).on = mask & 2;
        m.state(201).idx = (mask >> 2) & 3;
        m.state(12464).on = mask & 16;
        m.state(12460, 3).idx = (mask >> 5) % 9;
        if (pop == 24) {
            m.state(12244).tint = hsv(hue, .91f, 1);
            m.hue = hue;
            m.brightness = 1;
            m.saturation = .91f;
        }
    }
    if (version == 1) {
        if (reset)
            m.anim[875] = .22f;
        if (pop == 90) {
            m.yaw = hue;
            m.state(40, 1).on = mask != 0;
        }
        if (pop == 3 || pop == 4)
            m.state(pop == 3 ? 301 : 305).idx = mask;
        if (pop == 1 || pop == 2)
            for (int j = 0; j < 4; j++)
                m.state((pop == 1 ? 12600 : 12620) + j).on = mask & (1 << j);
        if (a >= 0)
            m.state(30).on = a;
        if (tr >= 0)
            m.state(31).on = tr;
        if (r >= 0)
            m.state(32).on = r;
        if (tab == 2)
            m.state(6041, 1);
    }
    for (int id : {302, 303, 304, 310, 312, 306, 307, 308})
        if (!(f >> m.state(id).amount))
            return false;
    if (version == 1) {
        auto &recoil = m.state(310).amount;
        if (recoil > .58f && recoil < .64f)
            recoil = .60f;
        auto &bullet = m.state(312).amount;
        if (bullet < .086f)
            bullet = .05263f;
        if (reset) {
            for (int j : {30, 31, 32, 40, 41, 42})
                m.anim[100 + j] = m.values[j].on;
            m.anim[45] = 1.f;
        }
    }

    static int prev = -1;
    if (pop != prev || reset) {
        prev = pop;
        m.open = -1;
        S boxes = "Head|Chest|Left Arm|Right Arm|Left Leg|Right Leg|Pelvis";
        switch (pop) {
        case 1:
            m.options(30, 569, Top + 106, "Aim Assist");
            break;
        case 2:
            m.options(31, 568, Top + 196, "Triggerbot");
            break;
        case 3:
            m.show(301, 1, 471, Top + 231, 154, 257, "", boxes);
            break;
        case 4:
            m.show(305, 1, 471, Top + 322, 154, 257, "", boxes);
            break;
        case 5:
            m.show(316, 1, 870, Top + 412, 154, 117, "", "In Air|Flashed|In Smoke");
            break;
        case 6:
            m.state(4330, 0, white);
            m.show(4330, 2, 579, Top + 267, 239, 241);
            break;
        case 12:
            m.options(12, 623, Top + 105, "Sun & Sky");
            break;
        case 13:
            m.options(13, 1010, Top + 105, "Fog & Weather");
            break;
        case 23:
            m.options(23, 970, Top + 105, "Chams");
            break;
        case 25:
            m.show(201, 0, 471, Top + 342, 154, 117, "",
                   "Tung Tung Sahur|Ballerina Cappuccina|Tralalero Tralala");
            break;
        case 24:
            m.state(12244, 0, rgb(0x87a9d2));
            m.show(12244, 2, 579, Top + 265, 239, 241);
            break;
        }
    }
    if (reset && pop)
        m.opening = 1;
    return true;
}
} // namespace tests
