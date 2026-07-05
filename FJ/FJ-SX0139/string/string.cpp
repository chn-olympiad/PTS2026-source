#include<bits/stdc++.h>
using namespace std;
const int N=205;
const int M=3005;
const int INF=1e9;
int c,tt,n,k;
char S[N],T[N];
int flag,cou;
bool check(int len){
    int res=0,flag=0;
    for(int i=1;i<=len;i++){
        int hh=0;
        for(int j=i;j<=len;j++){
            //cout<<i<<" , "<<j<<" and "<<hh<<endl;
            if(!hh){
                if(S[j-i+1]<T[j]) hh=-1;
                if(S[j-i+1]>T[j]) hh=1;
            }
            if(!hh){
                if(j-i+1==n) flag=1;
                else res++;
            }else if(hh==1) res++;
        }
    }
    //cout<<"res : "<<res<<" ; "<<"flag : "<<flag<<endl;
    return res==k&&flag;
}
void dfs(int x){
    if(cou) return;
    if(check(x-1)){
        cou=1;
        for(int i=1;i<x;i++) putchar(T[i]);
        puts("");
        return;
    }
    if(x==16) return;
    T[x]='0',dfs(x+1);
    if(cou) return;
    T[x]='1',dfs(x+1);
}
int f[M][2];
int calc(int x){
    if(x<n) return x*(x+1)/2;
    return n*(n-1)/2+(n-1)*(x-n+1);
}
int ss;
void put(int i,int op){
    if(!i) return;
    for(int j=1;calc(j)<=i;j++){
        if(j>=n){
            if(op&&f[i][1]==f[i-calc(j)][0]+j+1){
                put(i-calc(j),0);
                if(i!=calc(j)) putchar('1'),ss++;
                for(int k=0;k<j;k++) putchar('0'),ss++;
                return;
            }
            if(op&&f[i][1]==f[i-calc(j)][1]+j+1){
                put(i-calc(j),1);
                if(i!=calc(j)) putchar('1'),ss++;
                for(int k=0;k<j;k++) putchar('0'),ss++;
                return;
            }
        }else{
            if(op&&f[i][1]==f[i-calc(j)][1]+j+1){
                put(i-calc(j),1);
                if(i!=calc(j)) putchar('1'),ss++;
                for(int k=0;k<j;k++) putchar('0'),ss++;
                return;
            }
            if(!op&&f[i][0]==f[i-calc(j)][0]+j+1){
                put(i-calc(j),0);
                if(i!=calc(j)) putchar('1'),ss++;
                for(int k=0;k<j;k++) putchar('0'),ss++;
                return;
            }
        }
    }
}
void solve(){
    scanf("%d%d",&n,&k);
    scanf("%s",S+1);
    //T[1]='1',T[2]='0';
    //check(2);
    if(c<=3){
        cou=0,dfs(1);
        if(!cou) puts("Impossible");
        return;
    }else{
        memset(f,63,sizeof(f));
        f[0][0]=0;
        for(int i=1;i<=k;i++){
            for(int j=1;calc(j)<=i;j++){
                if(j>=n){
                    f[i][1]=min(f[i][1],min(f[i-calc(j)][0],f[i-calc(j)][1])+j+1);
                }else{
                    f[i][0]=min(f[i][0],f[i-calc(j)][0]+j+1);
                    f[i][1]=min(f[i][1],f[i-calc(j)][1]+j+1);
                }
            }
        }
        if(f[k][1]>INF) puts("Impossible");
        else{
            ss=0;
            put(k,1);
            //cout<<f[k][1]<<" and "<<ss<<endl;
            puts("");
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&tt);
    while(tt--) solve();
    return 0;
}
/*
0 1
1 1
1
*/