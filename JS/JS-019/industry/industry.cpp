#include<bits/stdc++.h>
using namespace std;
vector<int>g[100005];
int ff[21][100005];
int dep[100005];
int downdc[100005];
void dfs(int now,int fa){
    downdc[now]=0;
    dep[now]=dep[fa]+1;
    ff[0][now]=fa;
    for(int i=1;i<=20;i++){
        ff[i][now]=ff[i-1][ff[i-1][now]];   
    }
    for(auto x:g[now])if(x!=fa){
        dfs(x,now);
        downdc[now]=max(downdc[now],downdc[x]+1);
    }
}
int lca(int a,int b){
    if(dep[a]>dep[b])swap(a,b);
    int f=dep[b]-dep[a];
    for(int i=20;i>=0;i--){
        if((f>>i)&1)b=ff[i][b];
    }
    if(a==b)return a;
    for(int i=20;i>=0;i--){
        if(ff[i][a]!=ff[i][b]){
            a=ff[i][a];
            b=ff[i][b];
        }
    }
    return ff[0][a];
}
int maxf[100005];
int upc[100005];
void dfs2(int now,int fa,int sc){
    int aa=sc+1,bb=0;
    for(auto x:g[now])if(x!=fa){
        int w=downdc[x]+1;
        if(w>aa)swap(aa,w);
        if(w>bb)swap(bb,w);
    }
    upc[now]=sc;
    maxf[now]=aa;
    for(auto x:g[now])if(x!=fa){
        int w=downdc[x]+1;
        dfs2(x,now,w==aa?bb:aa);
    }
}
vector<array<int,3>>ques[100005];
struct p{
    mutable vector<p>ids;
    void sc()const{
        sort(ids.begin(),ids.end());
        reverse(ids.begin(),ids.end());
    }
    bool operator<(p b)const{
        sc();b.sc();
        for(int i=0;i<min(ids.size(),b.ids.size());i++){
            if(ids[i]<b.ids[i])return 1;
            if(b.ids[i]<ids[i])return 0;
        }
        return ids.size()<b.ids.size();
    }
    bool operator==(p b)const{
        sc();b.sc();
        return ids==b.ids;
    }
    void clear()const{
        ids.clear();
    }


};
int cnt=0;
int ans[100005];
p s[100005];
void fd2(p&r,int now,int fa){
    r.ids.push_back(s[now]);
    for(auto x:g[now])if(x!=fa){
        fd2(r,x,now);
    }
}
void forcedfs(int now,int fa){
    s[now].clear();
    for(auto x:g[now])if(x!=fa){
        forcedfs(x,now);
        fd2(s[now],x,now);
    }
    // cerr<<now<<' '<<s[now].ids.size()<<'\n';
    s[now].sc();
}
int nrr[100005];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int c;
    cin>>c;
    int n;
    cin>>n;
    for(int i=1;i<n;i++){
        int a,b;
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1,0);
    int m;
    cin>>m;
    if(c==1){
        int f=0;
        for(int i=1;i<=n;i++){
            if(g[i].size()==n-1){
                f=i;
                break;
            }
        }
        assert(f);
        while(m--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            vector<int>roots,pcs;
            if(o1==0||s==t){
                roots={s};
            }else{
                roots={f};
                if(s!=f)roots.push_back(s);
                if(t!=f)roots.push_back(t);
            }
            if(o2==0||s==t){
                pcs={t};
            }else{
                pcs={f};
                if(s!=f)pcs.push_back(s);
                if(t!=f)pcs.push_back(t);
            }
            int ans=0;

            for(auto rc:roots){
                for(auto wc:pcs){
                    int rank=-1;
                    if(rc==wc)rank=1;
                    else if(rc==f||wc==f)rank=2;
                    else rank=3;
                    ans+=rank<=r;
                }
            }
            cout<<ans<<'\n';
        }
    }else if(c==2){
        while(m--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int ans=-1;
            if(s==t)ans=1;
            else if(o1==0&&o2==0)ans=0;
            else if(o1==0||o2==0)ans=1;
            else ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
            cout<<ans<<'\n';
            
        }
    }else if(3<=c&&c<=4){
        dfs2(1,0,0);
        map<pair<int,int>,int>ec;
        for(int i=1;i<=n;i++){
            for(auto x:g[i]){
                ec[{i,x}]=1;
            }
        }
        for(int id=1;id<=m;id++){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int ans=0;
            if(s==t)ans=1;
            else if(!ec[{s,t}])ans=0;
            else{
                int w=dep[t]<dep[s]?upc[s]:downdc[t];
                if(w+1==maxf[s])ans=1;
                else ans=0;
            }
            //mostly correct for a random tree
            //but wa only on line 12394 on sample 10
            cout<<ans<<'\n';
            
        }

        
    }else if(n<=10){
        for(int i=1;i<=m;i++){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            ques[s].push_back({t,r,i});
        }
        for(int i=1;i<=n;i++){
            int root=i;
            forcedfs(i,0);
            vector<int>wc;
            for(int j=1;j<=n;j++)wc.push_back(j);
            sort(wc.begin(),wc.end(),[&](int a,int b){
                return s[a]<s[b];
            });
            int rank=0;
            for(int i=n-1;i>=0;i--){
                if(i==n-1||!(s[wc[i]]==s[wc[i+1]]))rank=n-i;
                nrr[wc[i]]=rank;
                // cerr<<root<<'|'<<wc[i]<<' '<<rank<<endl;
                // cerr<<s[wc[i]].ids.size()<<endl;
            }
            for(auto x:ques[i]){
                int pos=x[0],a=x[1],b=x[2];
                ans[b]=nrr[pos]<=a;
            }
        }
        for(int i=1;i<=m;i++)cout<<ans[i]<<'\n';
    }

}