#pragma once
#include "icons.hpp"
#include "../settings/layout.hpp"
#include <map>
#include <string>
#include <cstring>
#include <cctype>
namespace studio {
using S = std::string;
inline std::vector<S> split(const S &s) {
    std::vector<S> items;
    size_t p = 0;
    while (p <= s.size()) {
        auto q = s.find('|', p);
        items.push_back(s.substr(p, q - p));
        if (q == S::npos)
            break;
        p = q + 1;
    }
    return items;
}
inline C hsv(float h, float s, float v, float a = 1) {
    float r, g, b;
    ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
    return ImGui::ColorConvertFloat4ToU32({r, g, b, a});
}
struct Value {
    float amount = 0, k = 0, hover = 0, pressed = 0;
    int idx = 0;
    bool on = false, init = false;
    C tint = white;
    S key = "n/a";
};
struct Controls : Symbols {
    using Symbols::Symbols;
    std::map<int, Value> values;
    C ink = rgb(0xededf2), dim = rgb(0xa6a6b0), subtle = rgb(0x71727e), accent = theme, panel = rgb(0x24252c),
      well = rgb(0x2b2c34), canvas = rgb(0x18191f), overlay = rgb(0x1d1e24);
    int held = -1, listen = -1, open = -1, last = -1, kind = -1, part = 0;
    struct Popup {
        float x, y, w, h;
        S caption;
        std::vector<S> list;
    };
    Popup popover{};
    float opened = 0, opening = 0, hue = 0, saturation = 0, brightness = 1, opacity = 1, vel = 21;
    S copied;
    Value &state(int id, float initial = 0, C tint = white) {
        auto &v = values[id];
        if (!v.init) {
            v.init = true;
            v.on = initial > 0;
            v.amount = initial;
            v.idx = int(initial);
            v.k = v.on;
            v.tint = tint;
        }
        return v;
    }
    bool hit(int id, float x, float y, float width, float height) {
        auto &v = values[id];
        bool inside = hot(x, y, width, height);
        chase(v.hover, inside, vel);
        chase(v.pressed, inside && ImGui::IsMouseDown(0), 30);
        return click(x, y, width, height);
    }
    void show(int id, int type, float x, float y, float width, float height, S name = "", S list = "") {
        last = open = id;
        kind = type;
        opened = now;
        opening = 0;
        held = -1;
        part = 0;
        listen = -1;
        popover = {std::clamp(x, 4.f, float(Stage) - width - 5),
                   std::clamp(y, 5.f, float(H) - height - 6),
                   width,
                   height,
                   name,
                   split(list)};
        if (type == 2) {
            auto col = ImGui::ColorConvertU32ToFloat4(state(id).tint);
            ImGui::ColorConvertRGBtoHSV(col.x, col.y, col.z, hue, saturation, brightness);
            opacity = col.w;
        }
    }
    void toggle(int id, float x, float cy, bool on = false) {
        auto &v = state(id, on);
        if (hit(id, x - 7, cy - 14, 45, 28))
            v.on = !v.on;
        float k = chase(v.k, v.on, vel);
        C c = mix(subtle, accent, k);
        box(x, cy - 8.5f, 31, 17, fade(c, .235f + .14f * v.hover), 8.5f);
        float u = x + 9 + 13 * k;
        if (k > .01f)
            glow(u, cy, 12, accent, k * .17f);
        dot(u, cy, 4.75f - .65f * v.pressed, mix(mix(dim, ink, .18f * v.hover), accent, k));
        dot(u, cy, 1.3f, fade(canvas, .68f));
    }
    void rail(int id, float x, float cy, float width, float init, float max, S unit = "", float min = 0,
              int decimals = 0, S zero = "") {
        auto &v = state(id, init);
        if (hit(id, x - 3, cy - 19, width + 6, 32))
            held = id;
        if (held == id)
            v.amount = std::round(sat((ImGui::GetMousePos().x - x - 5) / (width - 10)) * (max - min) *
                                  powf(10.f, decimals)) /
                       ((max - min) * powf(10.f, decimals));
        float u = x + 5 + (width - 10) * v.amount;
        box(x, cy - 5, width, 10, well, 5);
        if (v.amount > .001f)
            box(x, cy - 5, u - x + 1, 10, accent, 5);
        float r = 5 + v.hover * .7f + v.pressed * .5f;
        dot(u, cy, r, ink);
        dot(u, cy, r * .48f, canvas);
        auto label =
            v.amount < .001f && zero.size() ? zero : number(min + v.amount * (max - min), decimals) + unit;
        txt(x + width, cy - 30, label, 12.5f, ink, 1, 1);
    }
    void choose(int id, float x, float y, float width, S options, int init = 0, bool multiple = false) {
        auto &v = state(id, float(init));
        auto list = split(options);
        int length = int(list.size());
        bool active = open == id;
        S text;
        if (multiple) {
            int count = 0;
            for (int j = 0; j < length; j++)
                if (v.idx & (1 << j)) {
                    count++;
                    text = list[j];
                }
            if (!count)
                text = "None";
            else if (count == length)
                text = "All";
            else if (count > 1)
                text = number(float(count)) + " selected";
        } else
            text = list[(unsigned)v.idx % length];
        if (hit(id, x, y, width, 35)) {
            float h = length * 35 + 12;
            float yy = y + 36;
            if (yy + h > H - 4 && y - h > Top)
                yy = y - h - 2;
            show(id, multiple ? 1 : 0, x, yy, width, h, "", options);
        }
        box(x, y, width, 35, mix(well, ink, v.hover * .033f), 9);
        clip(x + 7, y, width - 31, 35);
        txt(x + 14, y + 11, text, 11.8f, ink, 1);
        pop();
        chevron(x + width - 17, y + 18, 1 - 2 * chase(v.k, active, 20), dim);
    }
    void swatch(int id, float x, float y, C color) {
        auto &v = state(id, 0, color);
        if (hit(id, x - 11, y - 11, 22, 22))
            show(id, 2, 579, Top + 265, 239, 241);
        dot(x, y, 7.3f + v.hover, v.tint);
    }
    void binding(int id, float right, float cy) {
        auto &a = state(id);
        if (hit(id, right - 48, cy - 13, 48, 26))
            listen = id;
        if (listen == id)
            for (int j = ImGuiKey_NamedKey_BEGIN; j < ImGuiKey_MouseLeft; j++)
                if (ImGui::IsKeyPressed((ImGuiKey)j, false)) {
                    a.key = j == ImGuiKey_Escape ? "n/a" : ImGui::GetKeyName((ImGuiKey)j);
                    listen = -1;
                    break;
                }
        box(right - 42, cy - 13, 42, 26, listen == id ? accent : well, 9);
        mid(right - 21, cy, listen == id ? "..." : a.key, 11.5f, dim, 1);
    }
    void picker(int id, float x, float y) {
        float u = x + 11, b = y + 11;
        auto m = ImGui::GetMousePos();
        auto &a = values[id];
        grad(u, b, 217, 121, white, hsv(hue, 1, 1), false, 8);
        grad(u, b, 217, 121, 0, black, true, 8);
        if (click(u, b, 217, 121))
            part = 1;
        if (click(u, b + 134, 217, 13))
            part = 2;
        if (click(u, b + 153, 217, 13))
            part = 3;
        if (part == 1) {
            saturation = sat((m.x - u) / 217);
            brightness = 1 - sat((m.y - b) / 121);
        }
        if (part == 2)
            hue = sat((m.x - u) / 217);
        if (part == 3)
            opacity = sat((m.x - u) / 217);
        if (part)
            a.tint = hsv(hue, saturation, brightness, opacity);
        for (int j = 0; j < 6; j++)
            grad(u + j * 36, b + 134, 37, 13, hsv(j / 6.f, 1, 1), hsv((j + 1) / 6.f, 1, 1));
        grad(u, b + 153, 217, 13, well, hsv(hue, saturation, brightness), false, 6);
        for (int j = 0; j < 3; j++) {
            V p = j ? V{u + 6 + 205 * (j == 1 ? hue : opacity), b + 140.5f + (j - 1) * 19}
                    : V{u + 217 * saturation, b + 121 * (1 - brightness)};
            dl->AddCircle(p, 5, fade(black, .5f), 24, 2.4f);
            dl->AddCircle(p, 4.2f, white, 24, 1.8f);
        }
        char s[10];
        snprintf(s, sizeof s, "#%02X%02X%02X", a.tint & 255, (a.tint >> 8) & 255, (a.tint >> 16) & 255);
        box(u, b + 177, 121, 42, well, 17);
        txt(u + 14, b + 191, s, 13, ink, 1);
        for (int j = 0; j < 2; j++) {
            float cx = u + 149 + j * 46;
            if (hit(646 + j, cx - 20, b + 177, 41, 42)) {
                if (j == 0)
                    copied = s;
                else if (copied.size()) {
                    unsigned hex = 0;
                    if (sscanf_s(copied.c_str(), "#%x", &hex) == 1) {
                        a.tint = rgb(hex);
                        auto z = ImGui::ColorConvertU32ToFloat4(a.tint);
                        ImGui::ColorConvertRGBtoHSV(z.x, z.y, z.z, hue, saturation, brightness);
                        opacity = 1;
                    }
                }
            }
            dot(cx, b + 198, 20, mix(well, accent, values[646 + j].hover * .17f));
            icon(cx, b + 198, j ? 0xf328 : 0xf0c5, 14, ink);
        }
    }
};
} // namespace studio
