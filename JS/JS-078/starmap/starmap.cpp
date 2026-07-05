#include<bits/stdc++.h>
#define fir first
#define sec second
#define pb push_back
#define mp make_pair
#define lc(p) (p<<1)
#define rc(p) (p<<1|1)
#define gc getchar
#define pc putchar
#define pcn putchar('\n')
#define pck putchar(' ')
#include "starmap.h"

using namespace std;

void freo(){
    freopen("xxx.in","r",stdin);
    freopen("xxx.out","w",stdout);
}

int read(){
    int f=1,x=0;
    char ch=gc();
    while(ch!='-' && !isdigit(ch))ch=gc();
    if(ch=='-'){
        f=-1;
        ch=gc();
    }
    while(isdigit(ch)){
        x=(x<<3)+(x<<1)+(ch^48);
        ch=gc();
    }
    return f*x;
}

void print(int x){
    if(x<0){
        pc('-');
        x=-x;
    }
    if(x<10){
        pc(x^48);
        return;
    }
    print(x/10);
    pc((x%10)^48);
}

int testcase=0,T=0;
void init(int c,int t){
    testcase=c,T=t;
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    long long ans=1ll*n*(n-1)/2;
    report(ans);
}


/*
luogu:AutumnQ(uid=1038710)
STOSTOSTOSTOSTO LXGOD,TheSky233,rym,czx(AFOed) OrzOrzOrzOrzOrz
STOSTOSTOSTOSTO Cubber,chennie,chenmohan,tkhash,absi2011,offoff,throw_AC,Sving1024 OrzOrzOrzOrzOrz
password:TeamA$2026SX_Day2*AC~
I can't win SX.
I often recall the past.
chennieLS tql for Cubber.

Why changed README.pdf?
*/
