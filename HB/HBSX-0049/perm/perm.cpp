#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
constexpr int X=3e4+5,Y=105;

vector<int> res;
int pre[X],suf[X],mp[X];
int C,T,N;
bool vis[X];


void init(int c,int t)
{
    C=c; T=t;
}

int findl(int L,int R,int num)
{
    int l=0,r=L-1;
    while(l<r){
        int mid=l+r+1>>1;
        if(query(mid,R)<=num) r=mid-1;
        else l=mid;
    }
    return l;
}
int findr(int L,int R,int num)
{
    int l=R+1,r=N-1;
    while(l<r){
        int mid=l+r>>1;
        if(query(L,mid)<=num) l=mid+1;
        else r=mid;
    }
    return l;
}

void solve1()
{
    res.clear();
    memset(pre,0,sizeof pre);
    memset(mp,0,sizeof mp);
    memset(suf,0,sizeof suf);
    memset(vis,0,sizeof vis);
    int l=0,r=N-1;
    while(l<r){
        int mid=l+r>>1;
        if(query(0,mid)!=0) r=mid;
        else l=mid+1;
    }
    mp[l]=0; vis[0]=1;
    int L=l,R=l;

    int nw; bool flagl=0,flagr=0;

    
    if(l!=0&&l!=N-1){
        for(int i=1;i<N;i++){
            if(query(0,R)==i){
                int rp=findr(L,R,i);
                R=rp;
                vis[i]=1;
                mp[rp]=i, nw=i;
                if(rp==N-1){
                    flagr=1; break;
                } 
            }
            else if(query(L,N-1)==i){
                int lp=findl(L,R,i);
                L=lp;
                vis[i]=1;
                mp[lp]=i, nw=i;
                if(lp==0){
                    flagl=1; break;
                }
            }
            else{
                int p=L+1;
                while(p<R&&(mp[p]!=0||p==l)) p++; 
                mp[p]=i; vis[i]=1;
                nw=i;
            }
        }
    }
    else if(l==0){
        flagl=1;
    }
    else flagr=1;

    int p=L+1;


    if(flagr){
        for(int i=L-1;~i;i--){
            pre[i]=query(i+1,N-1);  // prefix min
        }
        for(int i=L-1;i;i--){
            if(pre[i]!=pre[i-1]) mp[i]=pre[i], vis[pre[i]]=1;
        }
        mp[0]=pre[0]; vis[pre[0]]=1;
        int f=0;
        for(int i=N-1;~i;i--){
            if(vis[i]) continue;
            while(f<N&&(mp[f]!=0||f==l)) f++;
            if(f==N) break;
            mp[f]=i;
        }
    }
    else if(flagl){
        for(int i=R+1;i<N;i++){
            suf[i]=query(0,i-1); // suffix min
        }
        for(int i=R+1;i<N-1;i++){
            if(suf[i]!=suf[i+1]) mp[i]=suf[i], vis[suf[i]]=1;
        }
        mp[N-1]=suf[N-1]; vis[suf[N-1]]=1;
        int f=N-1;
        
        for(int i=N-1;~i;i--){
            if(vis[i]) continue;
            while(~f&&(mp[f]!=0||f==l)) f--;
            if(f==-1) break;
            mp[f]=i;
        }
    }
    for(int i=0;i<N;i++){
        res.push_back(mp[i]);
    }
}

void solve2()
{
    res.clear();
    memset(pre,0,sizeof pre);
    memset(mp,0,sizeof mp);
    memset(suf,0,sizeof suf);
    memset(vis,0,sizeof vis);

    for(int i=1;i<N;i++){
        suf[i]=query(0,i-1);
    }
    for(int i=1;i<N-1;i++){
        if(suf[i]!=suf[i+1]) mp[i]=suf[i], vis[suf[i]]=1;
    }

    mp[N-1]=suf[N-1];
    vis[suf[N-1]]=1;

    int f=N-1;
    for(int i=N-1;i>0;i--){
        if(vis[i]) continue;
        while(f&&(mp[f]!=0)) f--;
        if(f==0) break;
        mp[f]=i;
    }
    for(int i=0;i<N;i++){
        res.push_back(mp[i]);
    }
}

void solve3()
{
    res.clear();
    memset(pre,0,sizeof pre);
    memset(mp,0,sizeof mp);
    memset(suf,0,sizeof suf);
    memset(vis,0,sizeof vis);

    int p=0;
    for(p=0;p<N;p++){
        int x=query(p+1,N-1);
        mp[p]=x;
        if(x==0) break;
    }
    int q=N-1;
    for(q=N-1;q>p;q--){
        int x=query(0,q-1);
        mp[q]=x;
    }
    for(int i=0;i<N;i++) res.push_back(mp[i]);
}

vector<int> perm(int n)
{
    N=n;
    if(C!=9&&C!=10&&C!=11&&C!=12) solve1();
    else if(C==9||C==10) solve2();
    else if(C==11||C==12) solve3();
    return res;
}

// bye~