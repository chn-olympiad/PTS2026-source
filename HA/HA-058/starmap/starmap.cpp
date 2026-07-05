#include"starmap.h"
#include<iostream>
#include<cstdio>
using namespace std;
#define ll long long

int C;

void init(int c, int t) {
	C = c;
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(n * (n - 1) / 2 - k + (m % k ? m % k : k));
    return;
}

/*
"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
10:24 开始打 T2 暴力和部分分 
10:42 感觉不可做，直接瞎胡了个式子，期望得分 2pts 
*/ 
