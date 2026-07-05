#include "perm.h"
#include<unordered_set>
void init(int c,int t){return;}
int pos0,res[105][105];
std::vector<int>ans;
std::unordered_set<int>st;
std::vector<int> perm(int n){
    ans.clear();ans.resize(n+5);
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)res[i][j]=-1;
    for(int i=0;i<n;i++)ans[i]=-1,st.insert(i);st.erase(0);
    for(int i=0;i<=n-1;i++){
        int p;
        if(res[i][i]!=-1)p=res[i][i];
        else p=res[i][i]=query(i,i);
        if(p!=0){
            ans[i]=0,pos0=i;break;
        }
    }
    int l=pos0,r=pos0,now=1;
    while(now<=n-1){
        int p1;
        if(res[0][r]!=-1)p1=res[0][r];
        else p1=res[0][r]=query(0,r);
        if(p1>now){
            for(int i=1;i<=l;i++){
                int tmp;if(res[i][r]!=-1)tmp=res[i][r];
                else tmp=res[i][r]=query(i,r);
                if(tmp==now){
                    ans[i-1]=now,st.erase(now);
                    if(res[i-1][r]!=-1)now=res[i-1][r];
                    else now=res[i-1][r]=query(i-1,r);
                    l=i-1;
                    int tmpnum=ans[i-1];
                    for(int j=l+1;j<=r-1;j++){
                        if(tmpnum==now-1)break;
                        if(ans[j]==-1)ans[j]=++tmpnum,st.erase(tmpnum);
                    }
                }
            }
        }else{
            for(int i=r+1;i<=n-1;i++){
                int tmp;if(res[l][i]!=-1)tmp=res[l][i];
                else tmp=res[l][i]=query(l,i);
                if(tmp>now){
                    ans[i]=now,st.erase(now),now=tmp,r=i;
                    int tmpnum=ans[i];
                    for(int j=l+1;j<=r-1;j++){
                        if(tmpnum==now-1)break;
                        if(ans[j]==-1)ans[j]=++tmpnum,st.erase(ans[j]);
                    }
                }
            }
        }
    }
    for(int i=0;i<n;i++){if(ans[i]==-1)ans[i]=*st.begin(),st.erase(st.begin());}
    std::vector<int> lastans;lastans.clear();
    for(int i=0;i<n;i++)lastans.push_back(ans[i]);
    return lastans;
}