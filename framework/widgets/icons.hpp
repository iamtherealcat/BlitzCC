#pragma once
#include "draw.hpp"
namespace studio {
struct Symbols : Surface {
    using Surface::Surface;
    void logo(float x, float y, float s = 1) {
        int start = dl->VtxBuffer.Size;
        C whiteLogo = rgb(0xf8f8fb);
        box(0, 0, 15, 12, whiteLogo, 2);
        dl->AddTriangleFilled({2, 7}, {10, 1}, {7, 7}, black);
        dl->AddTriangleFilled({12, 5}, {5, 11}, {7, 5}, black);
        box(18, 0, 4, 12, whiteLogo);
        box(18, 9, 13, 3, whiteLogo);
        box(34, 0, 4, 12, whiteLogo);
        box(41, 0, 17, 3, whiteLogo);
        box(47, 1, 4, 11, whiteLogo);
        box(60, 0, 17, 3, whiteLogo);
        box(60, 9, 17, 3, whiteLogo);
        line(61, 11, 76, 1, whiteLogo, 3);
        box(80, 9, 5, 3, whiteLogo);
        for (int j = 0; j < 2; j++) {
            float u = 98 + j * 23;
            int begin = dl->VtxBuffer.Size;
            dl->PathArcTo({u, 6}, 6, .43f, 5.85f, 36);
            dl->PathStroke(rgb(0xf54b90), 0, 3.8f);
            for (int i = begin; i < dl->VtxBuffer.Size; i++) {
                auto &p = dl->VtxBuffer[i].pos;
                p.x = u + (p.x - u) * 1.3f;
                p.y = 6 + (p.y - 6) * .8f;
            }
        }
        for (int i = start; i < dl->VtxBuffer.Size; i++) {
            auto &p = dl->VtxBuffer[i].pos;
            p.x = x + s * p.x;
            p.y = y + s * p.y;
        }
    }
    void symbol(int idx, float x, float y, C color) {
        switch (idx) {
        case 0:
            dl->AddCircle({x, y - 1}, 6.2f, color, 24, 1.6f);
            dot(x - 2, y - 2, 1.5f, color);
            dot(x + 2, y - 2, 1.5f, color);
            line(x - 3, y + 6, x + 3, y + 6, color, 2);
            break;
        case 1:
            dl->AddCircle({x, y}, 6.5f, color, 24, 1.8f);
            for (float s : {-1.f, 1.f}) {
                line(x + 4 * s, y, x + 8 * s, y, color, 1.6f);
                line(x, y + 4 * s, x, y + 8 * s, color, 1.6f);
            }
            break;
        case 2:
            edge(x - 6.5f, y - 6.5f, 13, 13, color, 3, 1.7f);
            dot(x - 2.7f, y - 2.7f, 1.35f, color);
            line(x - 5, y + 5, x + 2, y - 1, color, 1.6f);
            line(x + 2, y - 1, x + 6, y + 3, color, 1.6f);
            break;
        case 3:
            line(x - 6, y + 5, x + 6, y + 5, color, 1.6f);
            line(x - 5, y + 3, x - 5, y - 4, color, 1.7f);
            line(x - 4, y - 5, x + 5, y + 2, color, 1.7f);
            line(x + 5, y + 2, x + 6, y + 5, color, 1.7f);
            line(x - 4, y - 1, x - 1, y - 4, color, 1.4f);
            break;
        case 4:
            edge(x - 6, y - 6, 12, 12, color, 3, 1.6f);
            line(x - 6, y, x + 6, y, color, 1.5f);
            dot(x - 3, y - 3, 1, color);
            dot(x - 3, y + 3, 1, color);
            break;
        case 5:
            edge(x - 3, y - 6, 9, 11, color, 2, 1.4f);
            line(x - 6, y - 3, x - 6, y + 6, color, 1.6f);
            line(x - 6, y + 6, x + 2, y + 7, color, 1.6f);
            break;
        case 6:
            for (int j = 0; j < 3; j++) {
                line(x - 7, y - 3 + j * 3, x, y + j * 3, color, 1.5f);
                line(x, y + j * 3, x + 7, y - 3 + j * 3, color, 1.5f);
            }
            line(x - 7, y - 3, x, y - 6, color, 1.5f);
            line(x, y - 6, x + 7, y - 3, color, 1.5f);
            break;
        case 7:
            dl->AddCircle({x, y}, 2.4f, color, 16, 1.45f);
            for (int j = 0; j <= 32; j++) {
                float a = j * .19635f, r = j % 4 == 0 ? 5.7f : 7.25f;
                dl->PathLineTo({x + r * cosf(a), y + r * sinf(a)});
            }
            dl->PathStroke(color, ImDrawFlags_Closed, 1.55f);
            break;
        case 12:
            dl->AddCircle({x, y}, 6.6f, color, 24, 1.45f);
            line(x - 6, y - 2, x, y - 1, color, 1.3f);
            line(x, y - 1, x + 1, y + 6, color, 1.4f);
            line(x + 1, y - 2, x + 4, y - 5, color, 1.4f);
            line(x + 4, y + 2, x + 6, y + 1, color, 1.4f);
            break;
        case 13:
            line(x + 1, y - 7, x - 5, y + 1, color, 1.7f);
            line(x - 5, y + 1, x, y + 1, color, 1.7f);
            line(x, y + 1, x - 1, y + 7, color, 1.7f);
            line(x - 1, y + 7, x + 5, y - 1, color, 1.7f);
            line(x + 5, y - 1, x, y - 1, color, 1.7f);
            line(x, y - 1, x + 1, y - 7, color, 1.7f);
            break;
        case 8:
            dl->AddCircle({x - 1, y - 1}, 5, color, 24, 1.7f);
            line(x + 3, y + 3, x + 7, y + 7, color, 1.7f);
            break;
        case 9:
            edge(x - 6, y - 6, 13, 13, color, 3, 1.7f);
            edge(x - 3, y + 1, 7, 5, color, 1, 1.3f);
            line(x - 3, y - 3, x + 2, y - 3, color, 1.6f);
            break;
        case 10:
            edge(x - 6, y - 4, 13, 10, color, 2, 1.6f);
            line(x - 6, y - 6, x - 2, y - 6, color, 2);
            break;
        default:
            for (int j = -1; j < 2; j++)
                dot(x + j * 7, y, 2, color);
        }
    }
    void chevron(float x, float y, float direction, C c) {
        line(x - 5, y - 2 * direction, x, y + 2 * direction, c, 1.8f);
        line(x, y + 2 * direction, x + 5, y - 2 * direction, c, 1.8f);
    }
};
} // namespace studio
