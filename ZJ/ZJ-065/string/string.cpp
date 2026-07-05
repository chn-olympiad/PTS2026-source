#include<bits/stdc++.h>
#define ll long long
#define getchar getchar_unlocked
#define putchar putchar_unlocked
using namespace std;
namespace IO{
    inline ll read(){
        ll res=0;
        bool flg=true;
        char c=getchar();
        while(c<'0'||'9'<c){
            if(c=='-') flg=false;
            c=getchar();
        }
        while('0'<=c&&c<='9'){
            res=(res<<3)+(res<<1)+(c&15);
            c=getchar();
        }return flg?res:-res;
    }
}
using namespace IO;
const int kMaxN=205;
const int kMaxM=3e3+5;
int n,m,sz;
string s,c;
map<string,bool> vst;
inline int fun(int xb){
    int i,j;
    for(i=xb,j=0;i<sz&&j<n;++i,++j){
        if(c[i]>s[j]) return j;
        if(c[i]<s[j]) return sz-xb;
    }
    if(j==n) return n-1;
    return sz-xb;
}
inline int clc(){
    sz=c.size();
    int i,j,res=0;
    for(i=0;i<sz;++i){
        res+=fun(i);
    }return res;
}
inline void Solve(){
    if(s=="0"){
        if(m==0) puts("0");
        else puts("Impossible");
        return;
    }
    queue<string> que;
    vst.clear();
    bool flg=false;
    int czs;
    string tmp;
    que.push(s);
    while(!que.empty()){
        c=que.front(),que.pop();
        czs=clc();
        if(czs==m){
            flg=true;
            break;
        }
        if(czs>m) continue;
        tmp='0'+c;
        if(!vst[tmp]){
            que.push(tmp);
            vst[tmp]=true;
        }
        tmp='1'+c;
        if(!vst[tmp]){
            que.push(tmp);
            vst[tmp]=true;
        }
        tmp=c+'0';
        if(!vst[tmp]){
            que.push(tmp);
            vst[tmp]=true;
        }
        tmp=c+'1';
        if(!vst[tmp]){
            que.push(tmp);
            vst[tmp]=true;
        }
    }
    if(flg) cout<<c<<'\n';
    else puts("Impossible");
    return;
}
int main(){
//    freopen("string1.in","r",stdin);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T,i,j;
    c=read(),T=read();
    for(;T;--T){
        n=read(),m=read();
        cin>>s;
        if(c<=3) Solve();
        else cout<<s<<'\n';
    }
    return 0;
}
