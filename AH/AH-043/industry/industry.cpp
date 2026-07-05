#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
int deg[100010];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    scanf("%d",&c);
    int n;
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d %d",&u,&v);
        deg[u]++;
        deg[v]++;
    }
    int root;
    for(int i=1;i<=n;i++){
        if(deg[i]==n-1){
            root=i;
        }
    }
    int q;
    scanf("%d",&q);
    while(q--){
        int s,t,ox,oy,r;
        scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
        vector<int> ux,uy;
        if(ox==0){
            ux.push_back(s);
        }
        else{
            if(s==t){
                ux.push_back(s);
            }
            else{
                ux.push_back(s);
                ux.push_back(t);
                if(s!=root  &&  t!=root){
                    ux.push_back(root);
                }
            }
        }
        if(oy==0){
            uy.push_back(t);
        }
        else{
            if(s==t){
                uy.push_back(t);
            }
            else{
                uy.push_back(s);
                uy.push_back(t);
                if(s!=root  &&  t!=root){
                    uy.push_back(root);
                }
            }
        }
        int ans=0;
        for(int i=0;i<ux.size();i++){
            for(int j=0;j<uy.size();j++){
                int x=ux[i],y=uy[j],rnk;
                if(x==root){
                    if(y==root){
                        rnk=1;
                    }
                    else{
                        rnk=2;
                    }
                }
                else{
                    if(y==x){
                        rnk=1;
                    }
                    else if(y==root){
                        rnk=2;
                    }
                    else{
                        rnk=3;
                    }
                }
                if(rnk<=r){
                    ans++;
                }
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}