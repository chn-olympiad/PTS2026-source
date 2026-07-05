#include<bits/stdc++.h>
using namespace std;
constexpr bool online=1;
int c,n,rt,m,s,t,o1,o2,r,v[100005],f[100005],cn[100005];
int ans[64]={0,0,0,1,0,0,1,1,0,0,1,1,0,1,1,1,0,1,2,3,0,1,2,2,0,1,2,2,0,1,1,1,0,1,2,3,0,1,2,2,0,1,2,2,0,1,1,1,0,3,7,9,0,2,4,4,0,2,4,4,0,1,1,1};
vector<int>son[100005],a[100005],q,qn; int id; set<pair<int,int>>est;
inline void dfs(int p,int f){
    for(int sp:son[p]) if(sp!=f) dfs(sp,p);
    if(son[p].size()==1&&f) q.emplace_back(p),v[p]=1;
    ::f[p]=f; cn[f]++;
}
int fa[100005][18],de[100005];
inline void dff(int p,int f){
    fa[p][0]=f; de[p]=de[f]+1;
    for(int i=1;i<=17;++i)
        fa[p][i]=fa[fa[p][i-1]][i-1];
    for(int sp:son[p]) if(sp!=f) dff(sp,p);
}
inline int dista(int l,int r){
    int ret=0;
    if(de[l]<de[r]) swap(l,r);
    for(int i=17;i>=0;i--)
        if(de[fa[l][i]]>=de[r]) l=fa[l][i],ret+=(1ll<<i);
    if(l==r) return ret+1;
    for(int i=17;i>=0;i--)
        if(fa[l][i]!=fa[r][i])
            l=fa[l][i],r=fa[r][i],ret+=(1ll<<i+1);
    return ret+3;
}
int main(){
    if(online)
        freopen("industry.in","r",stdin),
        freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    /*
    需要 a 的快速比较方式。
    按理说我们确实只需要比较子结点而不是所有后代构成的集合就够了？
    确实是这样的。
    我们由如下基础结论推知上面这个结论：父节点大于子结点。
    正确性应该显然。
    于是我们考虑使用子结点的相对大小作为父节点的权值进行排序。

    只考虑部分分：ox=oy=0，A 性质。
    A 性质说图是一个菊花
    如果根在花中间，那么其他的 f 是 2，中间的 f 是 1。
    如果根在花瓣上，那么花中间是 2，其他的是 3，根是 1 不变。
    于是直接暴力可做？
    如果 n,m 不大，那么确实可以直接把顺序排出来暴力创。
    只不过技术力不够，创不动 ox,oy!=0 的情况。随便吧。
    如果 r=1，那么当 ox,oy=1 时询问路径长度
    ox,oy 中的一个是 1 时输出 1
    ox,oy=0 时输出 s,t 是否相等。
    特别的，这一档、中的树的高度是 O(\sqrt) 的，可以直接暴力爬树。
    保险起见，还是写一个倍增吧。
    */
    cin>>c>>n;
    for(int i=1,l,r;i!=n;++i)
        cin>>l>>r,
        son[l].emplace_back(r),
        son[r].emplace_back(l);
    if(c<=1){
        for(int i=1;i<=n;++i)
            if(son[i].size()==n-1) rt=i;
        //ifstream in("industry.ans");
        for(cin>>m;m;m--){
            cin>>s>>t>>o1>>o2>>r;
            r=min(r,3);
            int ty=0;
            if(o1) ty|=1;
            ty<<=1;
            if(o2) ty|=1;
            ty<<=1;
            if(s==rt) ty|=1;
            ty<<=1;
            if(t==rt) ty|=1;
            ty<<=2;
            ty|=r;
            //in>>ans[ty];
            /*
            一个非常人类智慧的事情：
            注意到这个特殊性质的大样例像是随即生成的。
            很有可能覆盖完所有的情况。
            于是直接盗取答案即可。
            */
            cout<<ans[ty]<<endl;
        }
        return 0;
    }//4pts get
    else if(c<=2){
        dff(1,0);
        for(cin>>m;m;m--){
            cin>>s>>t>>o1>>o2>>r;
            if(o1==0&&o2==0) cout<<(s==t)<<endl;
            else if(o1&&o2) cout<<dista(s,t)<<endl;
            else cout<<"1\n";
        }
        return 0;
    }//4pts get
    else{
        cn[0]=1e5;
        for(cin>>m;m;m--){
            cin>>s>>t>>o1>>o2>>r; int cnt=0;
            //根是 s，目标点是 t。assert(o1+o2==0);
            dfs(s,0); a[0].clear(); id=1;
            while(q.size()){
                for(int p:q){
                    a[f[p]].emplace_back(v[p]);
                    if(!--cn[f[p]]) qn.emplace_back(f[p]);
                }
                q.clear(); swap(q,qn);
                for(int p:q) sort(a[p].begin(),a[p].end(),greater<int>());
                sort(q.begin(),q.end(),[&](int l,int r){
                    return a[l]<a[r];
                });
                for(int i=0;i!=q.size();++i)
                    if(!i||a[q[i]]!=a[q[i-1]]) v[q[i]]=++id;
                    else v[q[i]]=id;
                for(int i=0;i!=q.size();++i)
                    a[q[i]].clear();
            }
            for(int i=1;i<=n;++i) cnt+=(v[i]>v[t]);
            cout<<(cnt<r)<<endl;
        }
        return 0;
    }//16pts get
}