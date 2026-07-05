#include"perm.h"
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;
#define ll long long
#define ull unsigned long long
#define maxn int(1e5+10)
inline ll read(){
	char c=getchar(); ll t=1,k=0;
	while('0'>c||c>'9'){if(c=='-') t=-1; c=getchar();}
	while('0'<=c&&c<='9'){k=k*10+(c^48); c=getchar();}
	return t*k;
}
int main(){
	freopen("u.txt","w",stdout);
	for(int i=1;i<=30000;i++){
		printf("if(n==%d)\nreturn std::vector<int>{",i);
		for(int j=0;j<i;j++)
			printf("a[%d]%c",j,j==i-1?' ':',');
		printf("};\n");
	}
}
//C:\Dev\Dev-Cpp\MinGW64\bin\g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

