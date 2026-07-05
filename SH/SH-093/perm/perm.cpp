#include<bits/stdc++.h>
#include "perm.h"
#define N 30002
int p[N],C,T,mex[12][12],ans[12];
bool got=0,vst[12];
void init(int c,int t){
    C=c;
}
void dfs(int x,int n){
    if(got)return;
    if(x>=n){
        for(int i=0;i<n;++i){
            bool exist[12];
            for(int j=0;j<=n;++j)exist[j]=0;
            for(int j=i,Mex=0;j<n;++j){
                exist[ans[j]]=1;
                while(exist[Mex])++Mex;
                if(Mex!=mex[i][j])return;
            }
        }
        got=1;
        return;
    }
    if(ans[x]==0){
        dfs(x+1,n);
        return;
    }
    for(int i=1;i<n;++i){
        if(vst[i])continue;
        vst[i]=1;
        ans[x]=i;
        dfs(x+1,n);
        vst[i]=0;
        if(got)return;
    }
}
std::vector<int> perm(int n){
    if(C==9||C==10){
        int mex[N],ans[N];
        bool exist[N];
        exist[0]=1;
        mex[0]=1;
        for(int i=1;i<n;++i){
            exist[i]=0;
            ans[i]=-1;
            mex[i]=query(0,i);
            if(mex[i-1]!=mex[i])exist[ans[i]=mex[i-1]]=1;
        }
        std::vector<int> ret;
        ret.push_back(0);
        for(int i=1,j=0;i<n;++i){
            if(ans[i]==-1){
                while(exist[j])++j;
                ans[i]=j;
                exist[j]=1;
            }
            ret.push_back(ans[i]);
        }
        return ret;
    }else if(C<4){
        for(int i=0;i<n;++i)ans[i]=-1;
        for(int i=0;i<n;++i)
            for(int j=i;j<n;++j){
                mex[i][j]=query(i,j);
            }
        for(int i=0;i<n;++i)
            if(mex[i][i]){
                ans[i]=0;
                break;
            }
        got=0;
        memset(vst,0,sizeof(vst));
        dfs(0,n);
        std::vector<int> ret;
        for(int i=0;i<n;++i)ret.push_back(ans[i]);
        return ret;
    }else{
        int L,R,l=0,r=n-1,queryLR=1,query0R,queryLn,i=1,ans[N];
        for(int p=0;p<n;++p)ans[p]=-1;
        while(l<=r){
            int mid=l+(r-l>>1);
            if(query(0,mid)>0)L=R=mid,r=mid-1;
            else l=mid+1;
        }
        ans[L]=0;
        query0R=query(0,R);
        queryLn=query(L,n-1);
        while(i<n){
            if(i<queryLR)
                for(int j=L+1;j<R;++j)
                    if(ans[j]==-1){
                        ans[j]=i;
                        ++i;
                        if(i>=queryLR)break;
                    }
            else if(i==query0R){
                l=0;
                r=L-1;
                while(l<=r){
                    int mid=l+(r-l>>1);
                    if(query(mid,R)==i)L=mid,l=mid+1;
                    else r=mid-1;
                }
                ans[L]=i;
                queryLn=query(L,n-1);
                ++i;
            }else{
                l=R+1;
                r=n-1;
                while(l<=r){
                    int mid=l+(r-l>>1);
                    if(query(L,mid)==i)R=mid,r=mid-1;
                    else l=mid+1;
                }
                ans[R]=i;
                queryLn=query(0,R);
                ++i;
            }
            queryLR=query(L,R);
        }
        std::vector<int> ret;
        for(int i=0;i<n;++i)ret.push_back(ans[i]);
        return ret;
    }
}
