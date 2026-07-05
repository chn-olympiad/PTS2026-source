#include<bits/stdc++.h>
using namespace std;
#define int long long
struct st{
    vector<int> s;
    int t;
    inline bool operator<(const st dd){
        for(int i=0;i<min(s.size(),dd.s.size());i++){
            if(s[i]<dd.s[i]){
                return 1;
            }
            if(s[i]>dd.s[i]){
                return 0;
            }
        }
        return s.size()<dd.s.size();
    }
    inline bool operator>(const st dd){
        for(int i=0;i<min(s.size(),dd.s.size());i++){
            if(s[i]>dd.s[i]){
                return 1;
            }
            if(s[i]<dd.s[i]){
                return 0;
            }
        }
        return s.size()>dd.s.size();
    }
    inline bool operator==(const st dd){
        for(int i=0;i<min(s.size(),dd.s.size());i++){
            if(s[i]!=dd.s[i]){
                return 0;
            }
        }
        return s.size()==dd.s.size();
    }
}a[100009];
vector<int> s[100009];
int p[100009];
int dep[100009];
int fa[100009];
inline void dfs(int t){
    for(auto v:s[t]){
        if(v==fa[t]){
            continue;
        }
        fa[v]=t;
        dep[v]=dep[t]-1;
        dfs(v);
    }
}
bool cmp(int x,int y){
    return dep[x]<dep[y];
}
int rk[100009];
int inn;
int gg[100009];
int rt[100009];
int pe[100009];
void fs(int t){
    for(auto v:s[t]){
        if(v!=rt[t]){
            rt[v]=t;
            pe[v]=pe[t]+1;
            fs(v);
        }
    }
}
signed main(){
    std::ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,n;
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        s[u].push_back(v),s[v].push_back(u);
    }
    fs(1);
    int m;
    cin>>m;
    while(m--){
        int ss,t,o1,o2,r;
        cin>>ss>>t>>o1;
        cin>>o2>>r;
        if(r==1){
            if(o1&&o2){
                int ans;
                ans=0;

                while(1){
                    if(pe[ss]>pe[t]){
                        swap(ss,t);
                    }
                    if(ss==t){
                        ans++;
                        break;
                    }
                    ans++,t=rt[t];
                }
                cout<<ans<<endl;
            }else{
                if(o1||o2){
                    cout<<1<<endl;
                }else{
                    cout<<(ss==t)<<endl;
                }
            }
            continue;
        }
        for(int i=1;i<=n;i++){
            p[i]=i;
            a[i].s.clear();
            fa[i]=0;
            rk[i]=0;
        }
        dfs(ss);
        sort(p+1,p+1+n,cmp);

        for(int i=1;i<=n;i++){
            int t;
            t=p[i];
            a[i].t=t;
            rk[t]=i;
            inn=0;
            for(auto v:s[t]){
                if(v!=fa[t]){
                    gg[++inn]=rk[v];
                }
            }
            sort(gg+1,gg+1+inn);
            for(int j=inn;j>=1;j--){
                //cout<<i<<endl;
                a[i].s.push_back(gg[j]);//cout<<a[i].s.size()<<endl;
            }
            //cout<<a[i].s.size()<<endl;
            int zz;
            zz=i;
            while(zz>1&&a[zz]<a[zz-1]){
                //cout<<a[zz].s.size()<<" "<<endl;
                swap(rk[a[zz].t],rk[a[zz-1].t]);
                swap(a[zz],a[zz-1]);
                zz--;
            }
            while(zz<=i){
                if(zz==1){
                    rk[a[zz].t]=1;
                }else{
                    if(a[zz]==a[zz-1]){
                        rk[a[zz].t]=rk[a[zz-1].t];
                    }else{
                        rk[a[zz].t]=rk[a[zz-1].t]+1;
                    }
                }
                ++zz;
            }
            //sort(a[i].s);
        }
        int ans;
        ans=1;
        for(int i=1;i<=n;i++){
            ans+=(rk[i]>rk[t]);
        }
        //cout<<ans<<endl;
        cout<<(ans<=r)<<endl;
    }
    return 0;
}
