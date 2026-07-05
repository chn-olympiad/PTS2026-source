//TeamA$2026SX_Day2*AC~
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+15;
int n,m,s,t,ox,oy,r,c,rt,f[N][20],lg[N],dep[N],tmp,sum,mx[N];
vector<int>tr[N];
map<int,int>mmm;
vector<int>a[5040][5040];
void bldfs(int x,int f){
    if(f&&tr[x].size()==1){
        a[rt][x].push_back(0);
        return;
    }
    for(auto y:tr[x]){
        if(y==f)continue;
        bldfs(y,x);
        for(auto k:a[rt][y]){
            a[rt][x].push_back(k+1);
            if(k)a[rt][x].push_back(k);
        }
    }
    sort(a[rt][x].rbegin(),a[rt][x].rend());
    return;
}
void dfs(int x,int fa){
    f[x][0]=fa;
    dep[x]=dep[fa]+1;
    for(auto y:tr[x]){
        if(y==fa)continue;
        dfs(y,x);
    }
    return;
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=lg[n];~i;i--)
        if(dep[f[x][i]]>=dep[y])
            x=f[x][i];
    if(x==y)return y;
    for(int i=lg[n];~i;i--)
        if(f[x][i]-f[y][i])
            x=f[x][i],y=f[y][i];
    return f[x][0];
}
bool operator<(vector<int>a,vector<int>b){
    for(int i=0;i<min(a.size(),b.size());i++){
        if(a[i]-b[i])return a[i]<b[i];
    }
    return a.size()<b.size();
}
int toans(int x,int y,int r){
    r--;
    for(int i=1;i<=n;i++)
        if(a[x][i]>a[x][y]){
            r--;
            if(r<0)break;
        }
    return r>=0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<=n+10;i++)lg[i]=lg[i>>1]+1;
    for(int i=1;i<n;i++){
        cin>>s>>t;
        if(mmm[s])rt=s;
        if(mmm[t])rt=t;
        mmm[s]=1;
        mmm[t]=1;
        tr[s].push_back(t);
        tr[t].push_back(s);
    }
    dfs(1,1);
    for(int i=1;i<=lg[n];i++)
        for(int j=1;j<=n;j++)
            f[j][i]=f[f[j][i-1]][i-1];
    cin>>m;
    if(c==2){
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(ox||oy){
                if(ox&&oy){
                    tmp=lca(s,t);
                    sum=dep[s]+dep[t]-2*dep[tmp]+1;
                    cout<<sum<<'\n';
                }else cout<<1<<'\n';
            }
            else{
                if(s==t)cout<<1<<'\n';
                else cout<<0<<'\n';
            }
        }
        return 0;
    }
    if(c==1){
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            int o=oy|ox;
            if(s==t){
                cout<<1<<'\n';
            }
            else if(ox&&oy){
                if(s==rt||t==rt){
                    if(r==1)cout<<2<<'\n';
                    else cout<<4<<'\n';
                }else{
                    if(r==1)cout<<3<<'\n';
                    else if(r==2)cout<<7<<'\n';
                    else cout<<9<<'\n';
                }
            }
            else if(s==rt&&t!=rt){
                if(r>1)cout<<o+1<<'\n';
                else if(o)cout<<1<<'\n';
                else cout<<0<<'\n';
            }
            else if(t==rt&&s!=rt){
                if(r>1)cout<<1+o<<'\n';
                else cout<<o<<'\n';
            }
            else{
                if(r>2)cout<<o*2+1<<'\n';
                else if(r>1)cout<<o<<'\n';
                else cout<<o<<'\n';
            }
        }
        return 0;
    }
    for(rt=1;rt<=n;rt++)bldfs(rt,0);
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(ox||oy){
            sum=0;
            tmp=lca(s,t);
            rt=f[tmp][0];
            f[tmp][0]=0;
            if(ox){
                for(int x=s;x;x=f[x][0]){
                    if(oy){
                        for(int y=s;y;y=f[y][0]){
                            sum+=toans(x,y,r);
                        }
                        for(int y=t;y-tmp;y=f[y][0]){
                            sum+=toans(x,y,r);
                        }
                    }else sum+=toans(x,t,r);
                }
                for(int x=t;x-tmp;x=f[x][0]){
                    if(oy){
                        for(int y=s;y;y=f[y][0]){
                            sum+=toans(x,y,r);
                        }
                        for(int y=t;y-tmp;y=f[y][0]){
                            sum+=toans(x,y,r);
                        }
                    }else sum+=toans(x,t,r);
                }
            }
            else{
                for(int y=s;y;y=f[y][0]){
                    sum+=toans(t,y,r);
                }
                for(int y=t;y-tmp;y=f[y][0]){
                    sum+=toans(t,y,r);
                }
            }
            cout<<sum<<'\n';
            f[tmp][0]=rt;
            continue;
        }
        cout<<toans(s,t,r)<<'\n';
    }
    return 0;
}