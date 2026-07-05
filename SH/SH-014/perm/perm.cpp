#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int hsjtl;
int hsjL, hsjR;
int hsja[30100];
int hsjque[30100];
bool hsjvis[30100];
int hsjtot;

void init(int c, int t) {
    return;
}

vector<int> perm(int n) {
	for (int i = 0; i < n; i++) {
		hsjvis[i] = 0;
	}
	vector<int> ans(n);
	int pos0 = 0;
	for (int i = 0; i < n; i++) {
		ans[i] = -1;
	}
	hsja[0] = n;
	for (int i = 1; i < n; i++) {
		hsja[i] = query(i, n - 1);
		if (!hsja[i]) {
			pos0 = i - 1;
			break;
		}
	}
	ans[pos0] = 0;
	for (int i = pos0 - 1; i >= 0; i--) {
		if (hsja[i] != hsja[i + 1]) {
			ans[i] = hsja[i + 1];
		}
	}
	hsja[n - 1] = n;
	for (int i = pos0; i < n - 1; i++) {
		hsja[i] = query(0, i);
	}
	for (int i = pos0 + 1; i < n; i++) {
		if (hsja[i] != hsja[i - 1]) {
			ans[i] = hsja[i - 1];
		}
	}
	for (int i = 0; i < n; i++) {
		if (ans[i] != -1) {
			hsjvis[ans[i]] = 1;
		}
	}
	hsjtl = 0;
	for (int i = 0; i < n; i++) {
		if (ans[i] != -1) {
			hsjque[++hsjtl] = i;
			if (i == pos0) {
				hsjL = hsjtl;
				hsjR = hsjtl;
			}
		}
	}
	hsjtot = 0;
	while (hsjtot < n && hsjvis[hsjtot]) {
		hsjtot++;
	}
	while (hsjL > 1 && hsjR < hsjtl) {
		int valL = hsjque[hsjL - 1];
		int valR = hsjque[hsjR + 1];
		if (ans[valL] < ans[valR]) {
			for (int i = hsjque[hsjL] - 1; i > valL; i--) {
				ans[i] = hsjtot;
				hsjtot++;
				while (hsjtot < n && hsjvis[hsjtot]) {
					hsjtot++;
				}
			}
			hsjL--;
		} else {
			for (int i = valR - 1; i > hsjque[hsjR]; i--) {
				ans[i] = hsjtot;
				hsjtot++;
				while (hsjtot < n && hsjvis[hsjtot]) {
					hsjtot++;
				}
			}
			hsjR++;
		}
	}
	while (hsjL > 1) {
		int valL = hsjque[hsjL - 1];
		for (int i = hsjque[hsjL] - 1; i > valL; i--) {
			ans[i] = hsjtot;
			hsjtot++;
			while (hsjtot < n && hsjvis[hsjtot]) {
				hsjtot++;
			}
		}
		hsjL--;
	}
	while (hsjR < hsjtl) {
		int valR = hsjque[hsjR + 1];
		for (int i = valR - 1; i > hsjque[hsjR]; i--) {
			ans[i] = hsjtot;
			hsjtot++;
			while (hsjtot < n && hsjvis[hsjtot]) {
				hsjtot++;
			}
		}
		hsjR++;
	}
	return ans;
}
