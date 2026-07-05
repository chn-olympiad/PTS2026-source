#include <bits/stdc++.h>
#include "perm.h"
//#include "grader.cpp"
using namespace std;

#define mem(a, x) memset(a, x, sizeof(a))
#define rep(i,a,x) for(int i=a;i<=x;i++)
#define dep(i,a,x) for(int i=a;i>=x;i--)
template<typename T> void MAX(T&a,T b){if(a<b) a=b;} 
template<typename T> void MIN(T&a,T b){if(a>b) a=b;} 
void pr() {cout<<endl;}
template<typename T, typename... Ts>void pr(T a, Ts... b) {cout<<a<<" "; pr(b...); }
/*
6
4 2 3 5 0 1
*/
int a[30010];
int id;
void init(int c,int t) {id = c; return;}

std::vector<int> perm(int n) {
	mem(a, 0);
	//step 1: find 0;
	int zero = -1;
	if(id!=9&&id!=10)
	{
		dep(i,20,0)
		{
			int p = zero+(1<<i);
			if(p<n)
			{
				if(!query(0,p)) zero = p; 
			}
		}
		zero++;
	}else zero = 0;
	set<int> s, pos;
	rep(i,0,n-1) s.insert(i);
	rep(i,0,n-1) pos.insert(i);
	auto op = [&](int i,int A){pos.erase(i); s.erase(A); a[i] = A;};
	op(zero,0);
	int l = zero, r = zero, found = 1;
	while(found<n)
	{
//		cout<<"---------------------\n";
		if(l == 0 || (r != n - 1 && query(0,r)==found))
		{
//			cout<<found<<" is on the right\n";
			//新的数在右边
			int q = 0, f = 1;
			while(r<n)
			{
				if((q=query(l,r+1))==found) r++;
				else {r++; f=0; op(r,found); break;}
			} 
//			assert(f == 0);
//			cout<<"tian"<<r<<endl;
			auto lit = pos.lower_bound(l) ,rit = pos.upper_bound(r);
			auto lnum = s.begin(), rnum = s.lower_bound(q);
			for(auto it = lit, numit = lnum; it != rit && numit != rnum; ) 
			{
				op(*(it++), *(numit++));
			}
			found = q;
		}else{
			//新的数在左边
//			cout<<found<<" is on the left\n";
			int q = 0, f = 1;
			while(l>=0)
			{
				if((q=query(l-1,r))==found) l--;
				else {l--;f=0;op(l,found);break;}
			} 
//			assert(f == 0);
//			cout<<"tian"<<l<<endl;
			auto lit = pos.lower_bound(l) ,rit = pos.upper_bound(r);
			auto lnum = s.begin(), rnum = s.lower_bound(q);
			for(auto it = lit, numit = lnum; it != rit && numit != rnum; ) 
			{
				op(*(it++), *(numit++));
			}
			found = q;
		}
//		cout<<"---------------------\n";
	}
	auto lit = pos.begin();
	auto rit = pos.end();
	auto lnum = s.begin();
	auto rnum = s.end();
	for(auto it = lit, numit = lnum; it != rit && numit != rnum; ) 
	{
		op(*(it++), *(numit++));
	}
//	rep(i,0,n-1) cout<<a[i]<<" ";;
//	cout<<endl;
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
    return std::vector<int>(a,a+n);
}	

//g++.exe "D:\SN-1009\perm\perm.cpp" "D:\SN-1009\perm\grader.cpp" -o "D:\SN-1009\perm\perm.exe" -std=gnu++14 -O2 -I"C:\Dev\Dev-Cpp\MinGW64\include" -I"C:\Dev\Dev-Cpp\MinGW64\x86_64-w64-mingw32\include" -I"C:\Dev\Dev-Cpp\MinGW64\lib\gcc\x86_64-w64-mingw32\4.9.2\include" -I"C:\Dev\Dev-Cpp\MinGW64\lib\gcc\x86_64-w64-mingw32\4.9.2\include\c++" -L"C:\Dev\Dev-Cpp\MinGW64\lib" -L"C:\Dev\Dev-Cpp\MinGW64\x86_64-w64-mingw32\lib" -static-libgcc

