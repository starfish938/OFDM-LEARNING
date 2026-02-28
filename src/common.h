#pragma once
#include <vector>
#include <cmath>

using cd = std::complex<double>;

constexpr int Nsc = 1024;
constexpr int Ncp = 16;
constexpr int Mofdm = 256;
constexpr int bps = 2;

constexpr double fc = 24e9;
constexpr double B = 100e6;
constexpr double df = B / Nsc;
constexpr double fs = B;
constexpr double Tcp = Ncp / fs;

constexpr double c0 = 3e8;

extern double Tsym;
extern double lambda;
extern double Tofdm;
struct Target {
    double range;      // 初始距离 (m)
    double velocity;   // 速度 (m/s)
    double rcs;        // 雷达截面积 (m^2)
};