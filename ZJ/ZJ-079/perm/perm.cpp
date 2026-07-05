#include<bits/stdc++.h>
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Fol(i,a,b) for(int i=b;i>=a;i--)
#define bug(a) cout<<" ( "<<#a<<" : "<<a<<" ) ";
#define bugln(a) cout<<" ( "<<#a<<" : "<<a<<" )\n";
#define bugg cout<<" --Debug ";
#define buggln cout<<" --Debug\n";
#define PII pair<int,int>
#define eb emplace_back
#define pb push_back
#include "perm.h"
using namespace std;

const int M=3e4+10,ha=998244353;

int C,T;
int fa[M];

void init(int c, int t){
    C=c,T=t;
}

int gtfa(int x){
    if(x==fa[x])return x;
    return fa[x]=gtfa(fa[x]);
}

std::vector<int> perm(int n){
    //bug("111")
    vector<int>ans(n);
    if(C==9||C==10){
        For(i,0,n-1){
            fa[i]=i;
        }
        ans[0]=0;
        fa[0]=1;
        Fol(i,0,n-2){
            int x=query(0,i);
            ans[i+1]=gtfa(fa[x]);
            //bug(x)bugln(gtfa(fa[x]))
            fa[x]=gtfa(fa[x]+1);
        }
        /*buggln
        For(i,0,n-1)bug(ans[i])
        buggln
        For(i,0,n-1)bug(gtfa(fa[i]))*/
        return ans;
    }
    //1:find 0
    int l=0,r=n-1,mid,pos0=-1;
    while(l<=r){
        mid=(l+r)>>1;
        if(query(0,mid)!=0){
            r=mid-1;
            pos0=mid;
        }else{
            l=mid+1;
        }
    }
    if(pos0==0){
        For(i,0,n-1){
            fa[i]=i;
        }
        ans[0]=0;
        fa[0]=1;
        Fol(i,0,n-2){
            int x=query(0,i);
            ans[i+1]=gtfa(fa[x]);
            //bug(x)bugln(gtfa(fa[x]))
            fa[x]=gtfa(fa[x]+1);
        }
        /*buggln
        For(i,0,n-1)bug(ans[i])
        buggln
        For(i,0,n-1)bug(gtfa(fa[i]))*/
        return ans;
    }
    ans[pos0]=-1;
    int p_l=pos0,p_r=pos0,nowmin=1;//the filled position of ans
    int tian_l=pos0-1,tian_r=pos0+1;
    while(!(p_l==0&&p_r==n-1)){
        //cout<<p_l<<' '<<p_r<<'\n';
        if(query(0,p_r)==nowmin&&p_r!=n-1){//the next target number is at right
            //int l=p_r+1,r=n-1,mid,pos=n-1,val,newval=nowmin+1;
            int pos=p_r,val,newval=nowmin+1;
            int stp=1;
            while(stp){
                    //bug(stp)
                if(stp+pos<=n-1){
                    val=query(p_l,pos+stp);
                    if(val==nowmin){//hai mei you dao
                        pos+=stp;
                        stp<<=1;
                    }else{//dao le
                        newval=val;
                        stp>>=1;
                    }

                }else{
                    stp>>=1;
                }

            }
            /*
            while(l<=r){
                mid=(l+r)>>1;
                val=query(p_l,mid);
                //bug(val)bug(p_l)bugln(mid)
                if(val!=nowmin){
                    pos=mid;
                    newval=val;
                    r=mid-1;
                }else{
                    l=mid+1;
                }
            }*/
            pos++;
            p_r=pos;
            //bug(newval)bugln(pos)
            ans[pos]=nowmin;
            int tian=p_l;
            for(int i=1;i<=newval-nowmin-1;i++){
                while(ans[tian]!=0)tian++;
                //bug(tian_l)
                ans[tian]=nowmin+i;
            }
            nowmin=newval;
        }else{
            /* l=0,r=p_l-1,mid,pos=0,val,newval=nowmin+1;
            //bugln(nowmin)
            while(l<=r){
                mid=(l+r)>>1;
                val=query(mid,p_r);
                //bug(l)bug(r)
                //bug(val)bug(mid)bugln(p_r)
                if(val!=nowmin){
                    pos=mid;
                    newval=val;
                    //bug(val)
                    l=mid+1;
                }else{
                    r=mid-1;
                }
            }*/
            int pos=p_l,val,newval=nowmin+1;
            int stp=1;
            while(stp){
                    //bug(stp)
                if(pos-stp>=0){
                    val=query(pos-stp,p_r);
                    if(val==nowmin){//hai mei you dao
                        pos-=stp;
                        stp<<=1;
                    }else{//dao le
                        newval=val;
                        stp>>=1;
                    }

                }else{
                    stp>>=1;
                }

            }
            pos--;
            p_l=pos;
            //bug(pos)
            //bug(nowmin)bug(newval)bugln(pos)
            ans[pos]=nowmin;
            int tian=p_l;
            for(int i=1;i<=newval-nowmin-1;i++){
                while(ans[tian]!=0)tian++;
                //bug(tian_l)
                ans[tian]=nowmin+i;
            }
            nowmin=newval;
        }
        /*buggln
        For(i,0,n-1)bug(ans[i])
        buggln*/
    }
    ans[pos0]=0;
    //For(i,0,n-1)printf("%d ",ans[i]);buggln
    return ans;
}
/*
9 1
6
0 5 2 1 4 3

9:50
T1 10pts (c9,10)
11:32
???pts (c9,10,1,2,3)
O(nlogn)+guo da yang li
11:53
kai shi ba er fen gai cheng bei zeng
13:00chong xie bei zeng
13:14
wan cheng bei zeng
*/
