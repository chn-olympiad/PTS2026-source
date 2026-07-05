#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int aa = 1e5+10;
vector<int>aaa;
int a, aaaa, aaaaa, aaaaaa, aaaaaaa;
void init(int aaaaaaaa, int aaaaaaaaa) {
	aaaaa = aaaaaaaa, aaaa = aaaaaaaaa;
	return;
}

void aaaaaaaaaa() {
	int aaaaaaaaaaa = 0, aaaaaaaaaaaa = a - 1;
	while (aaaaaaaaaaa < aaaaaaaaaaaa) {
		int aaaaaaaaaaaaa = aaaaaaaaaaa + (aaaaaaaaaaaa - aaaaaaaaaaa) / 2;
		if (query(0, aaaaaaaaaaaaa))aaaaaaaaaaaa = aaaaaaaaaaaaa;
		else aaaaaaaaaaa = aaaaaaaaaaaaa + 1;
	}
	aaaaaa = aaaaaaaaaaa, aaaaaaa = aaaaaaaaaaa;
}

int aaaaaaaaaaaaaa[aa];
int aaaaaaaaaaaaaaa[aa];
void aaaaaaaaaaaaaaaa() {
	for (int aaaaaaaaaaaaaaaaa = 0; aaaaaaaaaaaaaaaaa < a; aaaaaaaaaaaaaaaaa++)aaaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaa] = aaaaaaaaaaaaaaaaa;
}
int aaaaaaaaaaaaaaaaaa(int aaaaaaaaaaaaaaaaaaa) {
	if (aaaaaaaaaaaaaaaaaaa == aaaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaa])return aaaaaaaaaaaaaaaaaaa;
	aaaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaa] = aaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaa]);
	return aaaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaa];
}
void aaaaaaaaaaaaaaaaaaaaa(int aaaaaaaaaaaaaaaaaaa, int aaaaaaaaaaaaaaaaaaaa) {
	aaaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaa)] = aaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaa);
}
void aaaaaaaaaaaaaaaaaaaaaa() {
	aaaaaaaaaaaaaa[aaaaaa] = 0, aaaaaaaaaaaaaaaaaaaaa(aaaaaa, aaaaaa + 1);
	int aaaaaaaaaaaaaaaaaaaaaaa = 1;
	while (aaaaaaaaaaaaaaaaaaaaaaa < a) {
		bool aaaaaaaaaaaaaaaaaaaaaaaa = false;
		//判断方向
		if (query(0, aaaaaaa) > aaaaaaaaaaaaaaaaaaaaaaa)aaaaaaaaaaaaaaaaaaaaaaaa = true;
		if (aaaaaaaaaaaaaaaaaaaaaaaa) {
			while (aaaaaa >= 0) {
				aaaaaa--;
				int aaaaaaaaaaaaaaaaaaaaaaaaa = query(aaaaaa, aaaaaaa);
				if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa) {
					aaaaaaaaaaaaaa[aaaaaa] = aaaaaaaaaaaaaaaaaaaaaaa;
					aaaaaaaaaaaaaaaaaaaaa(aaaaaa, aaaaaa + 1);
					for (int aaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaaaaaaa + 1, aaaaaaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaa(aaaaaa); aaaaaaaaaaaaaaaaa < aaaaaaaaaaaaaaaaaaaaaaaaa; aaaaaaaaaaaaaaaaa++, aaaaaaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaaaaaaaaa + 1)) {
						aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaaaaaaaaaa] = aaaaaaaaaaaaaaaaa;
						aaaaaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaaaaaaaaa,aaaaaaaaaaaaaaaaaaaaaaaaaaa+1);
					}
					aaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaaaaaaaaa;
					break;
				}
			}
		} else {
			while (aaaaaaa < a) {
				aaaaaaa++;
				int aaaaaaaaaaaaaaaaaaaaaaaaa = query(aaaaaa, aaaaaaa);
				if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa) {
					aaaaaaaaaaaaaa[aaaaaaa] = aaaaaaaaaaaaaaaaaaaaaaa;
					aaaaaaaaaaaaaaaaaaaaa(aaaaaaa, aaaaaaa + 1);
					for (int aaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaaaaaaa + 1, aaaaaaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaa(aaaaaa); aaaaaaaaaaaaaaaaa < aaaaaaaaaaaaaaaaaaaaaaaaa; aaaaaaaaaaaaaaaaa++, aaaaaaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaaaaaaaaa + 1)) {
						aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaaaaaaaaaa] = aaaaaaaaaaaaaaaaa;
						aaaaaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaaaaaaaaa,aaaaaaaaaaaaaaaaaaaaaaaaaaa+1);
					}
					aaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaaaaaaaaa;
					break;
				}
			}
		}
	}
	for (int aaaaaaaaaaaaaaaaa = 0; aaaaaaaaaaaaaaaaa < a; aaaaaaaaaaaaaaaaa++)aaa.push_back(aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaa]);
	return;
}
void aaaaaaaaaaaaaaaaaaaaaaaaaaaa() {
	aaaaaa = 0, aaaaaaa = 0;
	aaaaaaaaaaaaaa[aaaaaa] = 0, aaaaaaaaaaaaaaaaaaaaa(aaaaaa, aaaaaa + 1);
	int aaaaaaaaaaaaaaaaaaaaaaa = 1;
	while (aaaaaaaaaaaaaaaaaaaaaaa < a) {
		while (aaaaaaa < a) {
			aaaaaaa++;
			int aaaaaaaaaaaaaaaaaaaaaaaaa = query(aaaaaa, aaaaaaa);
			if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa) {
				aaaaaaaaaaaaaa[aaaaaaa] = aaaaaaaaaaaaaaaaaaaaaaa;
				aaaaaaaaaaaaaaaaaaaaa(aaaaaaa, aaaaaaa + 1);
				for (int aaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaaaaaaa + 1, aaaaaaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaa(aaaaaa); aaaaaaaaaaaaaaaaa < aaaaaaaaaaaaaaaaaaaaaaaaa; aaaaaaaaaaaaaaaaa++, aaaaaaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaaaaaaaaa + 1)) {
					aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaaaaaaaaaaaa] = aaaaaaaaaaaaaaaaa;
					aaaaaaaaaaaaaaaaaaaaa(aaaaaaaaaaaaaaaaaaaaaaaaaaa,aaaaaaaaaaaaaaaaaaaaaaaaaaa+1);
				}
				aaaaaaaaaaaaaaaaaaaaaaa = aaaaaaaaaaaaaaaaaaaaaaaaa;
				break;
			}
		}
	}
	for (int aaaaaaaaaaaaaaaaa = 0; aaaaaaaaaaaaaaaaa < a; aaaaaaaaaaaaaaaaa++)aaa.push_back(aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaa]);
	return;
}
void aaaaaaaaaaaaaaaaaaaaaaaaaaaaa() {//单调序列，所以说扩大搜索范围
	int aaaaaaaaaaaaaaaaaaaaaaa = 1;
	int aaaaaaaaaaaaaaaaaaaaaaaaaa = 0;
	while (aaaaaaaaaaaaaaaaaaaaaaa < a) {
		if (aaaaaaaaaaaaaaaaaaaaaaaaaa == 0) {
			if (query(0, aaaaaa) > aaaaaaaaaaaaaaaaaaaaaaa)aaaaaaaaaaaaaaaaaaaaaaaaaa = -1;
			else aaaaaaaaaaaaaaaaaaaaaaaaaa = 1;
		}
		if (aaaaaaaaaaaaaaaaaaaaaaaaaa == -1) {
			while (aaaaaa >= 0) {
				aaaaaa--;
				int aaaaaaaaaaaaaaaaaaaaaaaaa = query(aaaaaa, a - 1);
				if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa) {
					aaaaaaaaaaaaaa[aaaaaa] = aaaaaaaaaaaaaaaaaaaaaaa;
					if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa + 1)aaaaaaaaaaaaaaaaaaaaaaaaaa = 1;
					else aaaaaaaaaaaaaaaaaaaaaaaaaa = -1;
					aaaaaaaaaaaaaaaaaaaaaaa++;
				}
			}
		} else {
			while (aaaaaaa < a) {
				aaaaaaa++;
				int aaaaaaaaaaaaaaaaaaaaaaaaa = query(0, aaaaaaa);
				if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa) {
					aaaaaaaaaaaaaa[aaaaaaa] = aaaaaaaaaaaaaaaaaaaaaaa;
					if (aaaaaaaaaaaaaaaaaaaaaaaaa > aaaaaaaaaaaaaaaaaaaaaaa + 1)aaaaaaaaaaaaaaaaaaaaaaaaaa = -1;
					else aaaaaaaaaaaaaaaaaaaaaaaaaa = 1;
					aaaaaaaaaaaaaaaaaaaaaaa++;
				}
			}
		}
	}
	for (int aaaaaaaaaaaaaaaaa = 0; aaaaaaaaaaaaaaaaa < a; aaaaaaaaaaaaaaaaa++)aaa.push_back(aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaa]);
	return;
}
void aaaaaaaaaaaaaaaaaaaaaaaaaaa(){
	for(int aaaaaaaaaaaaaaaaa=0;aaaaaaaaaaaaaaaaa<=a;aaaaaaaaaaaaaaaaa++){
		aaaaaaaaaaaaaa[aaaaaaaaaaaaaaaaa]=0;
	}
	aaa.clear(),aaaaaa=0,aaaaaaa=0;
}
std::vector<int>perm(int nN) {
	a = nN;
	aaaaaaaaaaaaaaaaaaaaaaaaaaa();
	aaaaaaaaaaaaaaaa();
	if (aaaaa == 9 || aaaaa == 10) {
		aaaaaaaaaaaaaaaaaaaaaaaaaaaa();
	} else if (aaaaa == 11 || aaaaa == 12) {
		aaaaaaaaaa();
		aaaaaaaaaaaaaaaaaaaaaaaaaaaaa();
	} else {
		aaaaaaaaaa();
		aaaaaaaaaaaaaaaaaaaaaa();
	}
	return aaa;
}
/*
距离考试结束23min
没上过神人大赏
来点关键词

bits\stdc++.h
int mian(){}
luogu
kkksc03
p P
退役
省队
高一 高二
//freopen("std.in","r",stdout);
//freopen("std.out","w",stdin);
index x0 x1 x2 x3 y0 y1 y2 y3
追忆 创飞
cout>> cin<< slove()

不是哥们词穷了
我要创造一个只有a的世界 
*/