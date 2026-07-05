#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define db double
#define i128 __int128
#define ui unsigned int 
#define ull unsigned long long
#define ui128 unsigned __int128

mt19937_64 rng_64(time(0));
ull X=rng_64();
ull rng(ull x){
	x^=X;
	x^=x<<13;
	x^=x>>7;
	x^=x<<17;
	x^=X;
	return x;
}

void init(int c, int t) {
    // freopen("prem2.in","r",stdin);
    return;
}
const int N=3e4;
// int f[N+10][N+10];
int mxl[N+10],mnr[N+10];
vector<int> ans;
vector<int> pos;//optimize find ans.
std::vector<int> perm(int n){
    for(int i=1;i<=n;i++) mxl[i]=-1,mnr[i]=n+1;
    mxl[n]=0,mnr[n]=n-1;
    int mex=n;
    for(int i=n;i>1;){
        int L=mxl[i],R=mnr[i];
        // cout<<"debug:"<<i<<" "<<L<<' '<<R<<' '<<mex<<'\n';
        // if(i>mex){
        //     mxl[i-1]=L,mnr[i-1]=R;
        //     continue;
        // }
        assert(L<R);
        int x=query(L+1,R),y=query(L,R-1);
        if(x>y){
            L++;
            int l=L,r=R,mid;
            while(l<=r){
                mid=l+r>>1;
                if(query(mid,R)==x) l=mid+1,L=mid;
                else r=mid-1;
            }
            mex=x;
        }
        else{
            R--;
            int l=L,r=R,mid;
            while(l<=r){
                mid=l+r>>1;
                if(query(L,mid)==y) r=mid-1,R=mid;
                else l=mid+1;
            }
            mex=y;
        }
        mxl[mex]=L,mnr[mex]=R;
        i=mex;
    }
    // for(int i=0;i<n;i++)
    //     for(int j=i;j<n;j++)
    //         f[i][j]=query(i,j);
    // for(int i=0;i<n;i++)
    //     for(int j=i;j<n;j++){
    //         mxl[f[i][j]]=max(mxl[f[i][j]],i);
    //         mnr[f[i][j]]=min(mnr[f[i][j]],j);
    //     }
    for(int i=n-1;i>=1;i--){
        mxl[i]=max(mxl[i],mxl[i+1]);
        mnr[i]=min(mnr[i],mnr[i+1]);
    }
    ans.clear();
    for(int i=0;i<n;i++) ans.push_back(-1);

    pos.clear();
    int lst_L=n+1,lst_R=-1;
    for(int i=1;i<=n;i++){
        int L=mxl[i],R=mnr[i];
        // cout<<"debug:"<<L<<" "<<R<<'\n';
        // cout<<"debug:"<<i<<' '<<(int)pos.size()<<' '<<L<<' '<<R<<'\n';
        if(L!=lst_L||R!=lst_R){
            if(i>1){
                if(L<lst_L){
                    for(int j=L+1;j<lst_L;j++) pos.push_back(j);
                    ans[L]=i-1;
                }
                else if(R>lst_R){
                    for(int j=lst_R+1;j<R;j++) pos.push_back(j);
                    ans[R]=i-1;
                }
            }
            else ans[L]=i-1;
        }
        else{
            int x=pos[(int)pos.size()-1];
            ans[x]=i-1;
            pos.pop_back();
            // for(int j=L;j<=R;j++)
            //     if(ans[j]==-1){
            //         ans[j]=i-1;
            //         break;
            //     }
        }
        lst_L=L,lst_R=R;
    }
    // cout<<(int)pos.size()<<'\n';
    // cout<<"debug:\n";
    // for(int i=0;i<n;i++) cout<<ans[i]<<' ';
    // cout<<'\n';
    return ans;
    // query(0, 3);
    // query(3, 4);
    // query(1, 5);
    // query(3, 5);
    // return std::vector<int>{4, 2, 5, 3, 0, 1};
}
/*
ulimit -s 1024000
g++ grader_perm.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall -Wshadow -Wextra
./perm
W_brute_test [8:51,8:58]
C_brute_test [,9:13]
W_100_part1 [,9:18](O(n log n) query ok.)
C_100_part1 [,9:30]
W_100_part2 [,9:34](O(n) print)
C_100 [,9:50](actully part1 bug.)
ok 100.
W_check [12:45,]
*/