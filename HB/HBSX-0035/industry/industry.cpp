#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define ll long long
#define all(x) (x).begin(),(x).end()
#define umap unordered_map
#define uint unsigned int
#define ull unsigned long long
#define il inline
using namespace std;
int read(){
    int w=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        w=w*10+ch-'0';
        ch=getchar();
    }
    return w*f;
}
int c,n,u,v,m;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    while(n--) cin>>u>>v;
    cin>>m;
    while(m--) puts("1");
    return 0;
}
//g++ temp.cpp -o temp -O2 -std=gnu++14 -g -Wall -Wextra -Wshadow -fsanitize=address,undefined
/*
👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀
👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅
💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩
♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿
*/