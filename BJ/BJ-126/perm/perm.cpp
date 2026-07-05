#include"perm.h"
#include<vector>
#include<random>
using namespace std;
const int maxn=30300;
int c,T,N,a[maxn],pl[maxn],lr[maxn],le,ri,nowmex,lek,rik;vector<int>v;
mt19937 rng((unsigned)(unsigned long long)new char);
void init(int C,int t){
    c=C,T=t;
}
int randd(){
    unsigned uuu=rng();
    if(uuu%(le+N-1-ri)<le)return 0;return 1;
}
void func(int i){
    if(randd()){
        int tt=query(le,N-1);
        for(int j=i;j<tt;j++)lr[j]=2;
        lr[tt]=1;
    }
    else{
        int tt=query(0,ri);
        for(int j=i;j<tt;j++)lr[j]=1;
        lr[tt]=2;
    }
}
vector<int> perm(int n){
    N=n;
    v.clear();for(int i=0;i<n;i++)a[i]=-1,pl[i]=n,lr[i]=0;
    if(c!=9&&c!=10){
        int l=0,r=n-1;
        while(l<r){
            int mid=l+r>>1;
            if(query(0,mid))r=mid;
            else l=mid+1;
        }
        a[l]=0,pl[0]=le=ri=l,nowmex=1,lek=rik=n+5;
    }
    else a[0]=0,pl[0]=0,nowmex=1,lek=rik=n+5;
    for(int i=1;i<n;i++){
        if(nowmex>i){
            if(lek<n){
                pl[i]=lek,a[lek]=i;
                while(lek>=le&&a[lek]!=-1)--lek;
                if(lek<le)lek=n+5;
            }
            else{
                pl[i]=rik,a[rik]=i;
                while(rik<=ri&&a[rik]!=-1)++rik;
                if(rik>ri)rik=n+5;
            }
            continue;
        }
        if(le==0)lr[i]=2;
        if(ri==n-1)lr[i]=1;
        // if(c==13||c==14){
        //     if(!lr[i])func(i);
        //     int ll=le,rr=ri;
        //     if(lr[i]==1){
        //         int l=0,r=le-1,mexx;
        //         while(l<r){
        //             int mid=l+r+1>>1,dd=query(mid,ri);
        //             if(dd>i)l=mid,mexx=dd;
        //             else r=mid-1;
        //         }
        //         a[l]=i,pl[i]=l,nowmex=mexx;
        //         if(l<ll-1&&lek>n)lek=ll-1;le=l;
        //     }
        //     else{
        //         int l=ri+1,r=n-1,mexx;
        //         while(l<r){
        //             int mid=l+r>>1,dd=query(le,mid);
        //             if(dd>i)r=mid,mexx=dd;
        //             else l=mid+1;
        //         }
        //         a[l]=i,pl[i]=l,nowmex=mexx;
        //         if(r>rr+1&&rik>n)rik=rr+1;ri=r;
        //     }
        //     continue;
        // }
        if(c==11||c==12){
            if(!lr[i])func(i);
            if(lr[i]==1)a[--le]=i,pl[i]=le;
            else a[++ri]=i,pl[i]=ri;
            continue;
        }
        if(!lr[i])func(i);
        if(le==0||lr[i]==2){
            int tt=0;
            while(1){
                tt=query(le,++ri);
                if(tt>i){
                    a[ri]=i,pl[i]=ri,nowmex=tt;break;
                }
                if(rik>n)rik=ri;
            }
            continue;
        }
        if(ri==n-1||lr[i]==1){
            int tt=0;
            while(1){
                tt=query(--le,ri);
                if(tt>i){
                    a[le]=i,pl[i]=le,nowmex=tt;break;
                }
                if(lek>n)lek=le;
            }
            continue;
        }
    }
    for(int i=0;i<n;i++)v.push_back(a[i]);//cout<<pl[i]<<" ";
    return v;
}
//g++ grader.cpp perm.cpp -o perm.exe -std=gnu++14 -O2 -static