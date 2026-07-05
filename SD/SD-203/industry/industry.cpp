bool M1;
#include<bits/stdc++.h>
using namespace std;
//never gonna say goodbye
//Iceturky
//Thank You,My Twilight
//there's a starman waiting in the sky
#define ll long long
#define pc putchar
#define gc getchar
#define pir pair<int,int>

ll read(){
    ll w,f=1;char c;
    while((c=gc())>'9'||c<'0')
        if(c=='-')f=-1;
    w=c-'0';
    while((c=gc())>='0'&&c<='9')
        w=w*10+c-'0';
    return w*f;
}

signed NEV[108],NE;

void print(ll x){
    if(x<0)
        pc('-'),x=-x;
    if(x==0)
        pc('0');
    while(x)
        NEV[++NE]=x%10,x/=10;
    while(NE)
        pc(NEV[NE--]+'0');
}
#define pb push_back
const int N=1e5+5;

struct edge{
    int v,nxt;
}e[N<<1];
int head[N],tott;
int in[N];
void add(int u,int v){e[++tott]={v,head[u]},head[u]=tott;in[u]++;}

int n;

int calc_flower(int s,int t,int r,int rt){
    if(s==rt){
        if(r==1)
            return (t==s);
        else
            return (1);
    }else{
        if(r==1)
            return (t==s);
        else if(r==2)
            return (t==rt||t==s);
        else
            return (1);
    }
}
int dep[N],fa[N];
vector<int> calc_link(int s,int t){
    vector<int>ans;
    while(s!=t){
        if(dep[s]<dep[t])swap(s,t);
        ans.pb(s);s=fa[s];
    }ans.pb(s);return ans;
}

void flower(){
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add(u,v),add(v,u);
    }
    int rt=0;
    for(int i=1;i<=n;i++)
        if(in[i]==n-1)
            rt=i;
    for(int i=1;i<=n;i++){
        if(i!=rt)
            dep[i]=1,fa[i]=rt;
    }
    int q=read();
    while(q--){
        int s=read(),t=read(),os=read(),ot=read(),r=read();
        vector<int>X=calc_link(s,os?t:s);
        vector<int>Y=calc_link(ot?s:t,t);
        int ans=0;
        for(int i:X)
            for(int j:Y)
                ans+=calc_flower(i,j,r,rt);
        print(ans),pc('\n');
    }
}

int Son[N];int top[N];
int sz[N];
void init(int u,int faa){
    fa[u]=faa;dep[u]=dep[faa]+1;sz[u]=1;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa)
            continue;
        init(v,u);
        sz[u]+=sz[v];
        Son[u]=sz[v]>sz[Son[u]]?v:Son[u];
    }
}
void gettp(int u,int faa,int tp){
    top[u]=tp;
    if(Son[u])
        gettp(Son[u],u,tp);
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa||v==Son[u])
            continue;
        gettp(v,u,v);
    }
}
int lca(int u,int v){
    while(top[u]!=top[v]){
        if(dep[top[u]]<dep[top[v]])
            swap(u,v);
        u=fa[top[u]];
    }return dep[u]<dep[v]?u:v;
}
int dis(int u,int v){
    int l=lca(u,v);return dep[u]+dep[v]-2*dep[l]+1;
}

void _r1(){
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add(u,v),add(v,u);
    }init(1,0);gettp(1,0,1);
    int q=read();
    while(q--){
        int s=read(),t=read(),os=read(),ot=read(),r=read();
        if(!os){
            if(!ot)
                print(s==t),pc('\n');
            else
                print(1),pc('\n');
        }else{
            if(!ot)
                print(1),pc('\n');
            else
                print(dis(s,t)),pc('\n');
        }
    }
}

const int M=2e3+5;

struct hhh{
    int u,r,id;
};
vector<hhh>Q[M];
int ans[M];
#define fi first
#define se second
vector<int>son[M][M];
bool s[M][M<<2];
int l[M][M],r[M][M];
string S[M];
int nrt=1;
void dfs_1(int u,int faa){
    priority_queue<pair<string,int>>q;sz[u]=1;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa)
            continue;
        dfs_1(v,u);
        q.push({S[v],v});sz[u]+=sz[v];
    }
    S[u]="1";
    while(!q.empty()){
        S[u]+=q.top().fi;
        son[1][u].pb(q.top().se);
        q.pop();
    }
    S[u]+="0";
}
void load_lr(int u,int faa){
    int pre=l[nrt][u]+1;
    for(int v:son[nrt][u]){
        l[nrt][v]=pre;
        load_lr(v,u);
        pre=r[nrt][v]+1;
    }r[nrt][u]=pre;
}
void get_1(){
    dfs_1(1,0);
    for(int i=1;i<=2*n;i++)
        s[1][i]=S[1][i-1]=='1';
    l[1][1]=1;
    load_lr(1,0);
}
const int mod1=998244853,mod2=1e9+9,base=251;
int p1[M<<2],p2[M<<2];
int h1[M<<2],h2[M<<2];
void hash_load(int id,int len){
    h1[0]=h2[0]=0;
    for(int i=1;i<=len;i++){
        h1[i]=1ll*h1[i-1]*base%mod1+(s[id][i]+1);
        h2[i]=1ll*h2[i-1]*base%mod2+(s[id][i]+1);
    }
}
pir get(int l,int r){
    return {(h1[r]-1ll*h1[l-1]*p1[r-l+1]%mod1+mod1)%mod1,(h2[r]-1ll*h2[l-1]*p2[r-l+1]%mod2+mod2)%mod2};
}
bool cmp(int a,int b){
    int lena=r[nrt][a]-l[nrt][a]+1,lenb=r[nrt][b]-l[nrt][b]+1;
    int L=0,R=min(lena,lenb),ans=0;
    while(L<=R){
        int mid=((L+R)>>1);
        if(get(l[nrt][a],l[nrt][a]+mid-1)==get(l[nrt][b],l[nrt][b]+mid-1))
            ans=mid,L=mid+1;
        else
            R=mid-1;
    }if(ans==min(lena,lenb)){
        return lena>lenb;
    }else{
        int na=s[nrt][l[nrt][a]+ans],nb=s[nrt][l[nrt][b]+ans];
        return na>nb;
    }
}
int rk[M];
void calc_other(int u,int faa){nrt=u;
    if(!Q[u].empty()){
        hash_load(u,n*2);nrt=u;
        vector<int>ele;for(int i=1;i<=n;i++)ele.pb(i);
        sort(ele.begin(),ele.end(),cmp);
        rk[ele[0]]=1;
        for(int i=1;i<ele.size();i++){
            int nw=ele[i],lst=ele[i-1];
            if(get(l[nrt][nw],r[nrt][nw])==get(l[nrt][lst],r[nrt][lst]))
                rk[nw]=rk[lst];
            else
                rk[nw]=i+1;
        }
        for(hhh i:Q[u])
            ans[i.id]=rk[i.u]<=i.r;
    }
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa)
            continue;
        nrt=u;
        int tot=2*n;
        for(int i=1;i<=2*n;i++){
            if(!(i>=l[u][v]&&i<=r[u][v]))
                s[u][++tot]=s[u][i];
        }hash_load(u,tot);
        l[u][u]=2*n+1,r[u][u]=tot;
        vector<int>vec;
        for(int j=head[v];j;j=e[j].nxt){
            int vv=e[j].v;
            vec.pb(vv);
        }sort(vec.begin(),vec.end(),cmp);
        for(int i=1;i<=n;i++){
            if(i!=v&&i!=u)
                son[v][i]=son[u][i];
            if(i==u){
                son[v][u]=son[u][i];
                for(int j=0;j<son[v][u].size();j++){
                    if(son[v][u][j]==v){
                        son[v][u].erase(son[v][u].begin()+j);break;
                    }
                }
            }
        }
            
        tot=1;
        s[v][1]=1;
        for(int i:vec){
            son[v][v].pb(i);
            for(int j=l[u][i];j<=r[u][i];j++)
                s[v][++tot]=s[u][j];
        }s[v][++tot]=0;
        nrt=v;
        l[v][v]=1;
        load_lr(v,0);
        calc_other(v,u);
        l[u][u]=1,r[u][u]=2*n;
    }
}
void _8(){p1[0]=p2[0]=1;
    for(int i=1;i<=4*n;i++){
        p1[i]=1ll*p1[i-1]*base%mod1;
        p2[i]=1ll*p2[i-1]*base%mod2;
    }
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add(u,v),add(v,u);
    }
    int q=read();
    for(int i=1;i<=q;i++){
        int s=read(),t=read();read(),read();int r=read();
        Q[s].pb({t,r,i});
    }
    get_1();
    calc_other(1,0);
    // for(int u=1;u<=n;u++){
    // for(int i=1;i<=2*n;i++){
    //     print(s[u][i]);
    // }pc('\n');}
    // for(int u=1;u<=n;u++){pc(' '),print(u),pc('\n');
    // for(int i=1;i<=n;i++){
    //     print(l[u][i]),pc(' '),print(r[u][i]),pc('\n');
    // }pc('\n');}
    // for(int u=1;u<=n;u++){pc(' '),print(u),pc('\n');
    // for(int i=1;i<=n;i++){
    //     print(i),pc('\n');
    //     for(int v:son[u][i])
    //         print(v),pc(' ');pc('\n');
    // }pc('\n');}
    for(int i=1;i<=q;i++)
        print(ans[i]),pc('\n');
}

bool M2;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
    cerr<<(&M1-&M2)/1024.0/1024.0<<endl;
    int c=read();n=read();
    if(c<=2){
        if(c==1)
            flower();
        else if(c==2)
            _r1();
    }else
        _8();
    return 0;
}
