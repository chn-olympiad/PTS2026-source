#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define pii pair<int,int>
#define fir first
#define sec second
using namespace std;
namespace FastIO{
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		if(f) x=-x;return ch;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char c[42];int cnt=0;
		while(x>9) c[++cnt]=x%10+'0',x/=10;c[++cnt]=x+'0';
		while(cnt) putchar(c[--cnt]);putchar(ch);
	}
}
using namespace FastIO;
int Tid,T;
void init(int Tid,int T){return;}
void starmap(int Sexy_Foxy,int love,int Valerain_Teach,int p,vector<int>U,vector<int>V){ //uwu
	report((int)(U.size()));
	while(p--){
		vector<int>vec;
		for(int i=1;i<=Valerain_Teach;i++) vec.emplace_back(i);
		invert(vec);
	}
}
