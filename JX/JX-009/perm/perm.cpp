#include<bits/stdc++.h>
#include"perm.h"
#define SX2026 using
#define RP namespace
#define PLUSPLUS std
#define debug(x) cout<<"clock="<<clock()<<' '<<#x<<'='<<(x)<<'\n'
SX2026 RP PLUSPLUS;
constexpr int N=3e4+5;
int seq[15],q[15][15],C,T;
bool flag=0;;
bitset<15>vis,_1,_2;
vector<int>seqbak;
void dfs(int lyr,int LYR){
    if(flag)return;
    if(lyr>LYR){
        //for(int i=1;i<=LYR;++i)cout<<seq[i]<<" \n"[i==LYR];
        bool ok=1;//,p=0;
        //if(seq[1]==4&&seq[2]==2&&seq[3]==3&&seq[4]==5&&seq[5]==0&&seq[6]==1)p=1;
        for(int i=1;i<=LYR;++i){
            bitset<N>_1;_1.set();
            for(int j=i;j<=LYR;++j){
                _1[seq[j]]=0;
                //if(p==1)cout<<i<<' '<<j<<' '<<_1._Find_first()<<' '<<q[i][j]<<'\n';
                if(_1._Find_first()!=q[i][j]){ok=0;break;}
            }if(!ok)break;
        }if(ok){
            flag=1;
            seqbak.clear();
            for(int i=1;i<=LYR;++i)seqbak.push_back(seq[i]);
        }
    }else{
        for(int i=0;i<LYR;++i){
            if(vis[i])continue;
            vis[i]=1;
            seq[lyr]=i;
            dfs(lyr+1,LYR);
            vis[i]=0;
        }
    }
}void init(int c,int t){
    //20260308 Yuukioe's Ending...
    //New period's Beginning...(in my Huafen Geci)
    //Good Luck to me, my whk life and my continuous OI life
    //Let me start baoli to let chutiren AK me fully instead of I AKing Day 2
    //BGM: I Don't Mind...(~10:30)
    C=c,T=t;
}
int stk[N],ans[N];
int bns(int l,int r){
    if(l==r)return l;
    int mid=(l+r)>>1;
    if(query(l-1,mid-1))return bns(l,mid);
    else return bns(mid+1,r);
}
std::vector<int> perm(int n){
    int nnn=n;
    if(C==11||C==12){
        int l=bns(1,n),r=l,nw=0;
        memset(ans,0,sizeof ans);
//        for(int i=1;i<=nnn;++i)cout<<i<<' '<<nnn<<' '<<(i<nnn)<<'\n';
        for(int i=1;i<=nnn;++i){
            ++nw;
            if(l!=1&&query(l-2,r-1)==i+1)ans[--l]=i;
            else ans[++r]=i;
        }
        seqbak.clear();
        for(int i=1;i<=n;++i)seqbak.push_back(ans[i]);
        return seqbak;
    }else if(C<=3){
        flag=0;seqbak.clear();
        //for(int i=0;i<n;++i)for(int j=i;j<n;++j)query(i,j);
        for(int i=0;i<n;++i)for(int j=i;j<n;++j)q[i+1][j+1]=query(i,j);
        dfs(1,n);
        return seqbak;
    }else if(C==9||C==10){
        int last=0;
        (*stk)=0;
        memset(ans,0,sizeof ans);
        for(int i=1;i<=n;++i){
            stk[++*stk]=i;
            int x=query(0,i-1);
            if(x!=last){
                for(int i=last;i<=x-1;++i)ans[stk[*stk]]=i,--*stk;
            }last=x;
            //debug(i);
            //for(int i=1;i<=n;++i)cout<<ans[i]<<" \n"[i==n];
        }seqbak.clear();
        for(int i=1;i<=n;++i)seqbak.push_back(ans[i]);
        return seqbak;
    }
}
/*
9 1
10
0 5 7 3 2 1 8 9 6 4
10
0 1 3 5 7 9 2 4 6 8

11 1
15
14 10 5 4 3 2 0 1 6 7 8 9 11 12 13 15

5
3 1 0 2 4

3
5
0 2 1 4 3
*/
