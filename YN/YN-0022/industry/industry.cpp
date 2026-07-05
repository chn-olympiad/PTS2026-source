#include <bits/stdc++.h>
using namespace std;
const int N=114514;
int n,m,s,t,ox,oy,r;
int vis[N];
int lvl[N];
vector<int>v[N];
vector<int>tree[N];
int f[N];
queue<int>q;
vector<int>st;
unordered_map<int,int>ump;
struct node{
    int pm;
    int num;
    int lv;
};
node d[N];

bool dx(node x,node y){
    if(x.lv!=y.lv)return x.lv>y.lv;
    return x.num<y.num;
}

bool dx2(int x,int y){
    return ump[x]<ump[y];
}

bool dx3(node x,node y){
    int a,b;
    for(int i=0;i<min(tree[x.num].size(),tree[y.num].size());i++){
        a=ump[tree[x.num][i]];
        b=ump[tree[y.num][i]];
        if(a==b)continue;
        return a<b;
    }
    return tree[x.num].size()<tree[y.num].size();
}

void build(int x){
    vis[x]=1;
    for(auto i:v[x]){
        if(vis[i]!=0)continue;
        tree[x].push_back(i);
        f[i]=x;
        build(i);
    }
    if(tree[x].empty()){
        q.push(x);
    }
    vis[x]=tree[x].size();
    return;
}

void level(int x){
    if(tree[x].empty()){
        lvl[x]=1;
        vis[f[x]]--;
        if(vis[f[x]]==0)q.push(f[x]);
        return;
    }
    int res=0;
    for(auto i:tree[x]){
        res=max(lvl[i],res);
    }
    vis[f[x]]--;
    if(vis[f[x]]==0)q.push(f[x]);
    lvl[x]=res+1;
    return;
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    if(c==1){
        int rod;
        int h[N];
        cin>>n;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            h[x]++;
            if(h[x]==2)rod=x;
            h[y]++;
            if(h[y]==2)rod=y;
        }
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(t==s){
                cout<<1<<"\n";
                continue;
            }
            if(ox==0&&oy==0){
                if(s==rod||t==rod){
                    if(r>=2){
                        cout<<1<<"\n";
                        continue;
                    }
                    cout<<0<<"\n";
                    continue;
                }
                if(r>=3){
                    cout<<1<<"\n";
                    continue;
                }
                cout<<0<<"\n";
                continue;
            }
            if(ox==0||oy==0){
                if(s==rod||t==rod){
                    if(r>=2){
                        cout<<2<<"\n";
                        continue;
                    }
                    cout<<1<<"\n";
                    continue;
                }
                if(r==1){
                    cout<<1<<"\n";
                }
                if(r==2){
                    cout<<2<<"\n";
                }
                if(r>=3){
                    cout<<3<<"\n";
                }
                continue;
            }
            if(s==rod||t==rod){
                if(r>=2){
                    cout<<4<<"\n";
                    continue;
                }
                cout<<2<<"\n";
                continue;
            }
            if(r==1){
                cout<<3<<"\n";
            }
            if(r==2){
                cout<<3+4<<"\n";
            }
            if(r>=3){
                cout<<3+4+2<<"\n";
            }
        }
        return 0;
    }
    cin>>n;
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    cin>>m;
    while(m--){
        memset(vis,0,sizeof(vis));
        memset(d,0,sizeof(d));
        for(int i=1;i<=n;i++)tree[i].clear();
        ump.clear();
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0){
            build(s);
            while(!q.empty()){
                level(q.front());
                d[q.front()].lv=lvl[q.front()];
                d[q.front()].num=q.front();
                q.pop();
            }
            sort(d+1,d+1+n,dx);
            int cnt;
            for(int i=1;i<=n;i++){
                if(d[i].lv!=d[i-1].lv){
                    cnt=i;
                    st.push_back(i);
                }
                d[i].pm=cnt;
                ump[d[i].num]=d[i].pm;
            }
            while(!st.empty()){
                int tl=st.back();
                st.pop_back();
                int bg=st.back();
                for(int i=bg;i<tl;i++){

                    sort(tree[i].begin(),tree[i].end(),dx2);
                }
                sort(d+bg,d+tl,dx3);
                for(int i=bg;i<tl;i++){
                    ump[d[i].num]=i;
                }
            }
            if(oy==0){
                if(ump[d[t].num]<=r){
                    cout<<1<<"\n";
                    continue;
                }
                cout<<0<<"\n";
                continue;
            }
            int ans=0;
            while(t!=s){
                if(ump[d[t].num]<=r){
                    ans++;
                }
                t=f[t];
            }
            cout<<ans<<"\n";
            continue;
        }
        build(s);
        int ans=0;
        while(t!=s){
            ans++;
            t=f[t];
        }
        cout<<ans<<"\n";
    }
    return 0;
}
