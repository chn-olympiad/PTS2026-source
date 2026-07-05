#include "starmap.h"
#include <map>
#include <queue>

using ll=long long;
void init(int c,int t){
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
    if(n<=8){
        std::map<ll,int>dis;
        std::map<ll,std::pair<int,ll> >frm;
        std::queue<ll>q;
        std::vector<std::pair<int,ll> >opt;
        int id[20][20],nowid=0;
        for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)id[i][j]=nowid++;
        for(int i=0;i<(1<<n)-1;i++){
            int one=0,xr=0;
            for(int j=0;j<n;j++)one+=(i>>j&1);
            if(one^k)continue;
            for(int x=0;x<n;x++)if(i>>x&1)for(int y=x+1;y<n;y++)if(i>>y&1)
                xr^=(1ll<<id[x][y]);
            opt.push_back({i,xr});
        }
        ll st=0;
        for(int i=0;i<m;i++){
            int uu=u[i],vv=v[i];
            uu-=1,vv-=1;
            if(uu>vv)std::swap(uu,vv);
            st|=(1ll<<id[uu][vv]);
        }
        int sz=(int)(opt.size());
        int nowmx=-1,ed;q.push(st);dis[st]=0;
        while(!q.empty()){
            ll t=q.front();q.pop();
            int d=dis[t],popc=0;
            for(int i=0;i<nowid;i++)popc+=(t>>i&1);
            if(popc>nowmx)nowmx=popc,ed=t;
            if(d==p)continue;
            for(int i=0;i<sz;i++){
                ll ne=(t^opt[i].second);
                if(dis.find(ne)==dis.end())dis[ne]=d+1,frm[ne]={opt[i].first,t},q.push(ne);
            }
        }
        report(nowmx);
        while(ed!=st){
            std::vector<int>op;
            for(int i=0;i<n;i++)if(frm[ed].first>>i&1)op.push_back(i+1);
            invert(op);
            ed=frm[ed].second;
        }
    }
    else{report(n*(n-1)/2);}
}
