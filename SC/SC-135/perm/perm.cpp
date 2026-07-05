#include <bits/stdc++.h>
#include "perm.h"

#ifndef PII
#define PII pair<int,int>
#endif

using namespace std;
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
const int N=3e4+5;
int que[105][105];
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
void init(int c,int t){
	
}
namespace BAOLI{
    namespace MY{
        namespace grader {
            int n, m;
            std::vector<int> p;
            int s[100];
            int ask(std::vector<int> w) {
                memset(s,0,sizeof s);
                for (int x: w) s[x] = 1;
                for (int i = 0; i < n; i++)
                    if (!s[i])
                        return i;
                return n;
            }
        }
        bool check(int n,vector<int> v){
            grader::n=n;
            for (int l = 0; l < n; l++)
                for (int r = l + 1; r < n; r++) {
                    int resp = grader::ask(std::vector<int>(v.begin() + l, v.begin() + r + 1));
                    int resq = que[l+1][r+1];
                    if (resp != resq) {
                        return 0;
                    }
                }
            return 1;
        }
    }

    bool f[N];
    vector<int> v;
    vector<int> ans;

    void dfs(int x,int n){
        if(x==n+1){
            if(MY::check(n,v)){
                ans=v;
            }
            return;
        }
        for(int i=0;i<n;i++){
            if(f[i]) continue;
            f[i]=1;
            v.push_back(i);
            dfs(x+1,n);
            v.pop_back();
            f[i]=0;
        }
    }
}
namespace BAOLI2{
    int A[N],B[N];
    int C[N];
    int match[N];
    int cho[N],vis[N];
    bool dfs(int x,int n){
        for(int i=0;i<n;i++){
            if(vis[i] || A[x]==i || B[x]==i || (C[x]!=0 && C[x]!=i)) continue;
            vis[i]=1;
            if(match[i]==0 || dfs(match[i],n)) {
                match[i]=x,cho[x]=i;
                return 1;
            }
        }
        return 0;
    }
    vector<int>  perm(int n){
        memset(C,0,sizeof C);
        memset(match,0,sizeof match);
        memset(cho,0,sizeof cho);
    
        for(int i=1,l=0;i<=n;i++){
            int x=query(0,i-1);
            A[i]=x,l=x;
            if(A[i]>A[i-1]) 
                C[i]=A[i-1];
        }
        for(int i=n,l=0;i>=1;i--){
            int x=query(i-1,n-1);
            B[i]=x,l=x;
            if(B[i]>B[i+1])
                C[i]=B[i+1];
        }

        for(int i=n;i>=1;i--){
            memset(vis,0,sizeof vis);
            dfs(i,n);
        }

        vector<int> ans;

        for(int i=1;i<=n;i++) {
            // cout<<cho[i]<<' ';
            ans.push_back(cho[i]); 
        }
        return ans;
    }
}
vector<int> perm(int n){
    if(n<=10){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(i>j) continue;
                que[i][j]=query(i-1,j-1);
            }
        }
        
        BAOLI::ans.clear();
        BAOLI::v.clear();
        
        
        BAOLI::dfs(1,n);
        return BAOLI::ans;
    }else{
        return BAOLI2::perm(n);
    }
	
}