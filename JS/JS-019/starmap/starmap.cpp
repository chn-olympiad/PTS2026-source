#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
bitset<256>fc[10004];
bitset<256>fcp[10004];
map<pair<int,int>,int>tid;
set<int>nxt[503];
void dr(vector<int>p){
    for(auto x:p){
        // cerr<<x<<' ';
        for(auto y:p){
            if(x<y){
                if(nxt[x].find(y)==nxt[x].end())nxt[x].insert(y);
                else nxt[x].erase(y);
            }
        }
    }
    // cerr<<'\n';
};
struct sdsd{
    int first;
    bitset<256>second;
};
bool operator<(sdsd a,sdsd b){
    return a.first<b.first;
}
bool operator>(sdsd a,sdsd b){
    return a.first<b.first;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(k==2){
        report(n*(n-1)/2);
        map<pair<int,int>,int>f;
        for(int i=0;i<m;i++)f[{u[i],v[i]}]=1;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!f[{i,j}])invert({i,j});
            }
        }
        return;
        
    }
    if(k==3){
        for(int i=1;i<=n;i++){
            nxt[i].clear();
        }
        for(int i=0;i<m;i++){
            nxt[u[i]].insert(v[i]);
        }
        vector<vector<int>>pt;
        for(int i=1;i<=n;i++){
            vector<int>dc={i};
            for(int j=i+1;j<=n;j++){
                if(nxt[i].find(j)==nxt[i].end()||j==n){
                    dc.push_back(j);
                    if(dc.size()>=3){
                        dr(dc);
                        pt.push_back(dc);
                        dc={i};
                    }
                }
            }
        }
        vector<int>rec;
        for(int i=1;i<n;i++)if(nxt[i].find(n)==nxt[i].end()){
            rec.push_back(i);
        }
        for(int i=0;i+1<rec.size();i+=2){
            dr({rec[i],rec[i+1],n});
            pt.push_back({rec[i],rec[i+1],n});
        }
        int res=0;
        for(int i=1;i<=n;i++){
            res+=nxt[i].size();
        }
        report(res);
        if(pt.size()<=p)for(auto w:pt){
            invert(w);
        }
        return;
    }
    int cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            cnt++;
            tid[{i,j}]=cnt;
        }
    }
    for(int i=1;i<=cnt;i++){
        fc[i].reset();
        fcp[i].reset();
    }
    int cr=0;
    for(int i=0;i<1ll<<n;i++){
        if(__builtin_popcount(i)==k){
            bitset<256>wc;
            bitset<256>zz;
            if(n<=8)zz[i]=1;
            vector<int>p;
            for(int j=0;j<n;j++){
                if((i>>j)&1){
                    p.push_back(j+1);
                }
            }
            for(auto x:p){
                for(auto y:p){
                    if(x<y)wc[tid[{x,y}]]=1;
                }
            }
            for(int i=1;i<=cnt;i++){
                if(wc[i]){
                    if(fc[i].count()){
                        wc^=fc[i];
                        zz^=fcp[i];
                    }else{
                        fc[i]=wc;
                        fcp[i]=zz;
                        cr++;
                        break;
                    }
                }
            }
        }
    }
    for(int i=1;i<=cnt;i++)if(fc[i].count()){
        for(int j=i+1;j<=cnt;j++){
            if(fc[i][j]&&fc[j].count()){
                fc[i]^=fc[j];
                fcp[i]^=fcp[j];
            }
        }
    }
    bitset<256>prp,pcp;
    prp.reset();
    pcp.reset();
    for(int i=0;i<m;i++){
        prp[tid[{u[i],v[i]}]]=1;
    }
    for(int i=1;i<=cnt;i++){
        if(prp[i]&&fc[i].count()){
            prp^=fc[i];
            pcp^=fcp[i];
        }
    }
    if(n<=8){

        vector<int>poses;
        for(int i=1;i<=cnt;i++){
            if(!fc[i].count())poses.push_back(i);
        }
        int st=0;
        for(auto x:poses){
            st=st*2+prp[x];
        }
        vector<sdsd>dp(1ll<<poses.size(),{-(int)1e9,0});
        dp[st]={0,pcp};
        for(int i=1;i<=cnt;i++)if(fc[i].count()){
            int w=0;
            for(auto x:poses){
                w=w*2+int(fc[i][x]);
            }
            // cerr<<w<<endl;
            auto p=dp;
            for(int j=0;j<p.size();j++){
                auto ww=p[j];
                ww.first+=1;
                ww.second^=fcp[i];
                dp[j^w]=max(dp[j^w],ww);
            }
        }
        sdsd ans={0,0};
        for(int i=0;i<dp.size();i++){
            auto x=dp[i];
            x.first+=__builtin_popcount(i);
            ans=max(ans,x);
        }
        report(ans.first);
        if(n<=8){
            // return;
            for(int i=0;i<1ll<<n;i++){
                if(__builtin_popcount(i)==k&&ans.second[i]){
                    vector<int>rr;
                    for(int j=0;j<n;j++)if((i>>j)&1)rr.push_back(j+1);
                    invert(rr);
                }
            }
        }
    }else{
        vector<int>poses;
        for(int i=1;i<=cnt;i++){
            if(!fc[i].count())poses.push_back(i);
        }
        int st=0;
        for(auto x:poses){
            st=st*2+prp[x];
        }
        vector<int>dp(1ll<<poses.size(),-1e9);
        dp[st]=0;
        for(int i=1;i<=cnt;i++)if(fc[i].count()){
            int w=0;
            for(auto x:poses){
                w=w*2+int(fc[i][x]);
            }
            // cerr<<w<<endl;
            auto p=dp;
            for(int j=0;j<p.size();j++){
                auto ww=p[j];
                ww+=1;
                dp[j^w]=max(dp[j^w],ww);
            }
        }
        int ans=0;
        for(int i=0;i<dp.size();i++){
            auto x=dp[i];
            x+=__builtin_popcount(i);
            ans=max(ans,x);
        }
        report(ans);
    }
    return;
}
