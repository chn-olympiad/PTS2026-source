#include "starmap.h"

int flag=0;
int cc=0;
int f[510][510];
void init(int c, int t) {
    cc=c;
    return;
}
std::vector<int> ans,tmp;
std::vector<std::vector<int> > path;
int vis[510];
bool check(){
    int res=0;
    for(auto x:tmp){
        for(auto y:tmp){
            if(x!=y){
                if(f[x][y]==0) res++;
                else res--;
            }
        }
    }
    if(res>0) return true;
    else return false;
}
void dfs(int step,int lim,int n){
    if(flag==1) return;
    if(step==lim){
        if(check()){
            for(auto x:tmp){
                ans.push_back(x);
            }
            flag=1;
        }
        return ;
    }
    for(int i=1;i<=n;i++){
        if(vis[i]==0){
            vis[i]=1;
            tmp.push_back(i);
            dfs(step+1,lim,n);
            tmp.pop_back();
            vis[i]=0;
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    path.clear();
    for(int i=1;i<=500;i++){
        for(int j=1;j<=500;j++){
            f[i][j]=0;
        }
    }
    for(int i=0;i<u.size();i++){
        f[u[i]][v[i]]=f[v[i]][u[i]]=1;
    }
    if(cc==5||cc==6||cc==7){
        int cnt=0,flg=1;
        while(cnt<p&&flg!=0){
            flg=0;
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    for(int l=j+1;l<=n;l++){
                        if(f[i][j]+f[i][l]+f[l][j]<=1&&cnt<p){
                            ans.clear();
                            cnt++;
                            flg=1;
                            ans.push_back(i);
                            ans.push_back(j);
                            ans.push_back(l);
                            path.push_back(ans);
                            f[i][j]=1-f[i][j];
                            f[j][i]=1-f[j][i];
                            f[i][l]=1-f[i][l];
                            f[l][i]=1-f[l][i];
                            f[l][j]=1-f[l][j];
                            f[j][l]=1-f[j][l];
                        }
                    }
                }
            }
        }


        int sum=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(f[i][j]==1) sum++;
            }
        }
        report(sum);
        for(auto x:path) invert(x);
        return ;
    }
    for(int i=1;i<=p;i++){
        ans.clear(); tmp.clear();
        for(int i=1;i<=n;i++) vis[i]=0;
        flag=0;
        dfs(0,k,n);
        if(ans.empty()) break;
        for(int j=0;j<ans.size();j++){
            for(int k=0;k<ans.size();k++){
                if(j!=k){
                    f[ans[j]][ans[k]]=1-f[ans[j]][ans[k]];
                }
            }
        }
        path.push_back(ans);
    }
    int res=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(f[i][j]==1) res++;
        }
    }
    report(res);
    for(auto x:path){
        invert(x);
    }
}
