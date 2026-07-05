#include<bits/stdc++.h>
using namespace std;

const int maxn=2e5+10;
bool vis[maxn];
int id,n,m;
vector<int> v[maxn];
int rt;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&id,&n);

    //fprintf(stderr,"%d %d\n",i,j);

    int a,b;
    for(int i=1;i<n;i++){
        scanf("%d%d",&a,&b);
        v[a].push_back(b);
        v[b].push_back(a);
    }
    if(id==0){
        int rt=1;
        for(int i=1;i<=n;i++){
            if(v[i].size()==n-1) rt=i;
        }
        scanf("%d",&m);
        int s,t,x,y,r;
        vector<int> resx,resy;
        for(int i=1;i<=m;i++){
            resx.clear(),resy.clear();
            scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
            resx.push_back(s),resy.push_back(y);
            if(x==1){
                resx.push_back(y);
                if(y!=rt) resx.push_back(rt);
            }
            if(y==1){
                resy.push_back(x);
                if(x!=rt) resy.push_back(rt);
            }
            int ans=0;
            for(int k1:resx){
                for(int k2:resy){
                    int pos=0;
                    if(k1!=rt){
                        if(k2==rt) pos=n-1;
                        else if(k2==k1) pos=n;
                        else pos=1;
                    }else{
                        if(k2==k1) return n;
                        else return 1;
                    }
                    ans+=pos<=r;
                }
            }
            printf("%d\n",ans);
        }
    }
    return 0;
}