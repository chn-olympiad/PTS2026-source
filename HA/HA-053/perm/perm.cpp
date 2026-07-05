#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int T=0;
bool Ican=0;

void init(int c, int t) {
	if(c<=3) Ican=1;
	if(c>=9&&c<=10) T=1;
	if(c>=11&&c<=12) T=2;
	if(c>=13&&c<=14) T=3;
	return;
}
int qans[30004],stk[30004],pos[30004],nopos[30004];
int l,r,rt;
int t=1;
int val = 1;
vector<int> perm(int n) {
	int cnt=0;
	vector<int> ansers(n);
	switch(T) {
		case 0:
			break;
		case 1:
			ansers[0]=0;
			ansers[n-1]=query(0,n-2);
			t=1,rt=1;
			for(int i=1; i<n-1; i++) {
				int q=query(0,i);
//				int q;
//				qans[rt] = q;
				if(q>t) ansers[i] = t,t=q;
//				pos[++cnt] = rt;
//				stk[cnt] = q;
				nopos[q] = i;
			}
			val=1;
			for(int i=1; i<=n; i++) {
				while(nopos[val]) val++;
				if(ansers[i]) continue;
				ansers[i] = val++;
			}
			break;
		case 2:
			for(int i=0; i<n; i++) {
				int p=query(i,i);
				if(p==1) {
					l=r=i;
					ansers[r] = 0;
					break;
				}
			}
			t=1;
			while(t<n) {
				if(l>1) {

					int p=query(l-1,r);
					if(p!=t+1) {
						r++;
						ansers[r] = t;
						t++;
					} else {
						l--;
						ansers[l] = t;
						t++;
					}
				} else {
					int p=query(l,r+1);
					if(p==t+1) {
						r++;
						ansers[r] = t;
						t++;
					} else {
						l--;
						ansers[l] = t;
						t++;
					}
				}
			}
			break;
		case 3:
			ansers[0] = 0;
			break;
	}
	return ansers;
}/*
 g++ grader.cpp perm.cpp -o perm -O2 -static -std=gnu++14 -I"C:\Program Files (x86)\Dev-Cpp\MinGW64\include" -I"C:\Program Files (x86)\Dev-Cpp\MinGW64\x86_64-w64-mingw32\include" -I"C:\Program Files (x86)\Dev-Cpp\MinGW64\lib\gcc\x86_64-w64-mingw32\4.9.2\include" -I"C:\Program Files (x86)\Dev-Cpp\MinGW64\lib\gcc\x86_64-w64-mingw32\4.9.2\include\c++" -L"C:\Program Files (x86)\Dev-Cpp\MinGW64\lib" -L"C:\Program Files (x86)\Dev-Cpp\MinGW64\x86_64-w64-mingw32\lib"
*/
