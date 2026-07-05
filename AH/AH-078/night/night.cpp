#include<bits/stdc++.h>
using namespace std;
int t,n,m,r;
vector<int> a,b,d,k;
bool flag;
void dfs(vector<int> c,int s,vector<int> g){
    if(flag) return ;
    if(s==n-m){
        if(c==b){
            printf("Yes\n");
            for(int u:g){
                printf("%d ",u);
            }
            printf("\n");
            flag=1;
        }
        return ;
    }
    k=c;
    g.push_back(1);
    k.push_back(k[0]^k[1]);
    k.erase(k.begin(),k.begin()+1);
    k.erase(k.begin(),k.begin()+1);
    dfs(k,s+1,g);
    k=c;
    g.erase(g.end()-1,g.end());
    g.push_back(2);
    k.insert(k.begin(),k[k.size()-2]^k[k.size()-1]);
    k.erase(k.end()-1,k.end());
    k.erase(k.end()-1,k.end());
    dfs(k,s+1,g);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&r,&t);
    while(t--){
        scanf("%d%d",&n,&m);
        a.clear();
        b.clear();
        for(int i=1,x;i<=n;i++){
            scanf("%d",&x);
            a.push_back(x);
        }
        for(int i=1,x;i<=m;i++){
            scanf("%d",&x);
            b.push_back(x);
        }
        flag=0;
        dfs(a,0,d);
        if(!flag){
            printf("No\n");
        }
    }
    return 0;
}

