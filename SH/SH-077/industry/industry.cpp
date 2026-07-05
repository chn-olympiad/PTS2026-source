#include<bits/stdc++.h>
using namespace std;
int n,m,c,s,t,ox,oy,r,cnt,deg[101010],X,dep[101010],fa[101010][17],cp[4020][4020],e_[5050],num[5050];
vector<int>G[101010];
pair<int,int>E[201010];
map<pair<int,int>,int>M;
void dfs_fa(int u,int p){
    fa[u][0]=p;dep[u]=dep[p]+1;
    for(int i=1;i<17;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int v:G[u])if(v!=p)dfs_fa(v,u);
}int lca(int u,int v){
    if(dep[u]>dep[v])swap(u,v);
    for(int i=16;~i;i--)if(dep[fa[v][i]]>=dep[u])v=fa[v][i];
    for(int i=16;~i;i--)if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
    if(u!=v)u=fa[u][0];
    return u;
}int gt_cmp(int i,int j){
    //cout<<"entering "<<i<<' '<<j<<' '<<endl;
    if(cp[i][j])return cp[i][j];
    if(cp[j][i]){
        if(cp[j][i]==1)cp[i][j]=1;
        else cp[i][j]=5-cp[j][i];
        return cp[i][j];
    }
    //cout<<i<<' '<<j<<' '<<"phase 1\n";
    int u1=E[i].first,u2=E[j].first,p1=E[i].second,p2=E[j].second;
    if(deg[u1]==1||deg[u2]==1){
        if(deg[u1]==1&&deg[u2]==1)return cp[i][j]=1;
        if(deg[u1]==1)return cp[i][j]=2;
        return cp[i][j]=3;
    }

    //cout<<i<<' '<<j<<' '<<"phase 2\n";
    vector<int>g1,g2;
    for(int v:G[u1])if(v!=p1)g1.push_back(v);
    for(int v:G[u2])if(v!=p2)g2.push_back(v);
    sort(g1.begin(),g1.end(),[&](int a,int b){int i_=M[make_pair(a,u1)],j_=M[make_pair(b,u1)];return gt_cmp(i_,j_)==3;});
    sort(g2.begin(),g2.end(),[&](int a,int b){int i_=M[make_pair(a,u2)],j_=M[make_pair(b,u2)];return gt_cmp(i_,j_)==3;});
    //cout<<i<<' '<<j<<' '<<"midterm\n";
    for(int i5=0;i5<min(g1.size(),g2.size());i5++){
        int v1=g1[i5],v2=g2[i5];
        int i_=M[make_pair(v1,u1)],j_=M[make_pair(v2,u2)];
        int c_=gt_cmp(i_,j_);
        //cout<<i<<' '<<j<<' '<<i_<<' '<<j_<<' '<<c_<<"("<<v1<<','<<u1<<"),("<<v2<<','<<u2<<")"<<' '<<p1<<' '<<p2<<endl;
        if(c_==2)return cp[i][j]=2;
        if(c_==3)return cp[i][j]=3;
    }
    //cout<<i<<' '<<j<<' '<<"phase 3\n";
    if(g1.size()>g2.size())return cp[i][j]=3;
    if(g1.size()<g2.size())return cp[i][j]=2;
    return cp[i][j]=1;
}void dfs_d(int u,int p){
    e_[u]=M[make_pair(u,p)];
    for(int v:G[u])if(v!=p)dfs_d(v,u);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v,G[u].push_back(v),G[v].push_back(u),deg[u]++,deg[v]++,E[++cnt]={u,v},E[++cnt]={v,u};
        if(5<=c)M[make_pair(u,v)]=cnt-1,M[make_pair(v,u)]=cnt;
    }
    for(int i=1;i<=n;i++)if(deg[i]>1)X=i;
    cin>>m;
    if(c==2)dfs_fa(1,0);
    if(5<=c){
        for(int i=1;i<=cnt;i++){
            for(int j=1;j<=cnt;j++){
                if(i==j)cp[i][j]=1;
                else if(!cp[i][j])gt_cmp(i,j);
                //if(i%100==0)cerr<<"cmp["<<E[i].first<<"<-"<<E[i].second<<"]["<<E[j].first<<"<-"<<E[j].second<<"]="<<cp[i][j]<<' '<<"which is "<<i<<' '<<j<<";\n";
            }
        }
    }
    for(int i=1;i<=m;i++){
        cin>>s>>t>>ox>>oy>>r;
        int ans=0;
        if(c==1){
            if(ox==0&&oy==0){
                if(s==X){
                    if(t==X)ans=1;
                    else ans=(r>1);
                }else{
                    if(t==s)ans=1;
                    else if(t==X)ans=(r>1);
                    else ans=(r>2);
                }
            }if(ox==0&&oy==1){
                if(s==X){
                    if(t==X)ans=1;
                    else ans=(r>1?2:1);
                }else{
                    if(t==s)ans=1;
                    else if(t==X)ans=(r>1?2:1);
                    else ans=(r>2?3:r);
                }
            }if(ox==1&&oy==0){
                if(s==X){
                    if(t==X)ans=1;
                    else ans=(r>1?2:1);
                }else{
                    if(t==s)ans=1;
                    else if(t==X)ans=(r>1?2:1);
                    else ans=(r>2?3:r);
                }
            }if(ox==1&&oy==1){
                if(s==X){
                    if(t==X)ans=1;
                    else ans=(r>1?4:2);
                }else{
                    if(t==s)ans=1;
                    else if(t==X)ans=(r>1?4:2);
                    else ans=(r>2?9:(r>1?7:3));
                }
            }
        }else if(c==2){
            if(ox==0&&oy==0)ans=(s==t);
            if(ox==0&&oy==1)ans=1;
            if(ox==1&&oy==0)ans=1;
            if(ox==1&&oy==1){
                int l=lca(s,t);
                ans=dep[s]+dep[t]-2*dep[l]+1;
            }
        }else if(5<=c){
            if(s==t)ans=1;
            else{
                dfs_d(s,0);
                for(int i=1;i<=n;i++)num[i]=i;
                sort(num+1,num+1+n,[&](int n_,int m_){
                     if(n_==s)return 1;
                     if(m_==s)return 0;
                     int i_=e_[n_],j_=e_[m_];
                     return (cp[i_][j_]==3)?1:0;
                });
                //cout<<"sorted array =";
                //for(int i=1;i<=n;i++)cout<<num[i]<<' ';
                //cout<<endl;
                int rk=-1;
                for(int i=1;i<=n;i++)if(num[i]==t){rk=i;break;}
                //cout<<"rank = "<<rk<<endl;
                while(rk>2&&cp[e_[num[rk]]][e_[num[rk-1]]]==1)rk--;
                //cout<<"rank = "<<rk<<endl;
                if(rk<=r)ans=1;
                else ans=0;
            }
        }

        cout<<ans<<endl;
    }
}
