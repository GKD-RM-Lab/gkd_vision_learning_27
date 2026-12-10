#include <iostream>
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

char c;
int n;
int x = 320, y = 240;  // 准星位置
int Count = 0;         // 目前检测装甲板个数

struct result {  // 装甲板检测结果
    int id;      // 添加序号
    int color;   // 颜色
    int left, top;  // 左上角坐标
    int width, height, area;  // 装甲板长度、宽度，面积
    int centreX, centreY;         // 装甲板中心位置
    int distance;          // 准星与装甲板中心距离
};
vector<result> detect;

bool operator<(const result x, const result y) {
    if (x.distance == y.distance && x.area == y.area) 
        return x.id < y.id;
    if (x.distance == y.distance) 
        return x.area > y.area;
    return x.distance < y.distance;
}

void inspectArmorPlate();                               // 检测装甲板
int calcDistance(int x_c, int y_c, int x_a, int y_a);   // 计算中心位置
void printMove();                                       // 打印操作

int main() {
    // freopen("in.txt", "r", stdin);

    while (true) {
        cin >> c;
        if (c == 'q') break;
        if (c == 'x') {  // 有新的装甲板检测结果
            inspectArmorPlate();
            printMove();
        } else {
            cin >> n;
            if (c == 'a') x -= (x >= n) ? n : x;
            if (c == 'd') x += (639 - x >= n) ? n : 639 - x;
            if (c == 'w') y -= (y >= n) ? n : y;
            if (c == 's') y += (479 - y >= n) ? n : 479 - y;
            cout << "准星: (" << x << ", " << y << ")\n";
        }
    }
    return 0;
}

void inspectArmorPlate() {
    result r;
    cin >> r.color >> r.left >> r.top >> r.width >> r.height;

    if (r.color == 0)             return;   // 为蓝色装甲板，忽略
    if (r.width * r.height < 400) return;   // 面积过小，忽略
    
    r.id = ++ Count;
    r.centreX = r.left + (r.width  >> 1);
    r.centreY = r.top  + (r.height >> 1);
    r.area = r.width * r.height;

    r.distance = calcDistance(x, y, r.centreX, r.centreY);

    detect.push_back(r);
}

int calcDistance(int x_c, int y_c, int x_a, int y_a) {
    return abs(x_c - x_a) + abs(y_c - y_a);
}

void printMove() {
    if (Count == 0) { cout << "无有效目标\n"; return; }

    for (result& r : detect) {
        r.distance = calcDistance(x, y, r.centreX, r.centreY);
    }
    sort(detect.begin(), detect.end());
    
    result r = detect[0];
    string s = "";

    if (r.centreX == x && r.centreY == y) s = "[]";   // 准星已经位于装甲板中央
    else {
        string direction_x, direction_y, delta_x, delta_y;
        direction_x = (r.centreX < x) ? "a" : "d";
        direction_y = (r.centreY < y) ? "w" : "s";
        delta_x = to_string(abs(r.centreX - x));
        delta_y = to_string(abs(r.centreY - y));
        s = "[";
        if (delta_x != "0") s += (direction_x + " " + delta_x);
        if (delta_x != "0" && delta_y != "0") s += " ";
        if (delta_y != "0") s += (direction_y + " " + delta_y);
        s += "]"; 
    }

    cout << "最近敌方装甲板: (" << r.centreX << ", " << r.centreY << "), "
         << "距离: " << r.distance << ", "
         << "调整: " << s << "\n";
}