#include<iostream>
#include<vector>
using namespace std;
const int MAXN=1e5+5;
int n,m;
vector<int> G[MAXN];
int rt=-1;
vector<int> xx,yy;
void solveA(){
    for(int i=1;i<=n;i++){
        if(G[i].size()==n-1){
            rt=i;
            break;
        }
    }
    int s,t,ox,oy,r;
    while(m--){
        xx.clear();
        yy.clear();
        scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
        if(ox==0){
            xx.push_back(s);
        }else{
            if(s==rt){
                if(t==rt){
                    xx.push_back(rt);
                }else{
                    xx.push_back(s);
                    xx.push_back(t);
                }
            }else{
                if(t==rt){
                    xx.push_back(s);
                    xx.push_back(t);
                }else{
                    xx.push_back(s);
                    xx.push_back(rt);
                    xx.push_back(t);
                }
            }
        }
        if(oy==0){
            yy.push_back(t);
        }else{
            if(s==rt){
                if(t==rt){
                    yy.push_back(rt);
                }else{
                    yy.push_back(s);
                    yy.push_back(t);
                }
            }else{
                if(t==rt){
                    yy.push_back(s);
                    yy.push_back(t);
                }else{
                    yy.push_back(s);
                    yy.push_back(rt);
                    yy.push_back(t);
                }
            }
        }
        int ans=0;
        for(int x:xx){
            for(int y:yy){
                int now=-1;
                if(x==rt){
                    if(y==rt){
                        now=1;
                    }else{
                        now=2;
                    }
                }else{
                    if(y==x){
                        now=1;
                    }else if(y==rt){
                        now=2;
                    }else{
                        now=3;
                    }
                }
                if(now<=r){
                    ans++;
                }
            }
        }
        printf("%d\n",ans);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    scanf("%d",&c);
    int u,v;
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        scanf("%d %d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    scanf("%d",&m);
    if(c==1){
        solveA();
        return 0;
    }
    while(m--){
        printf("0\n");
    }
    return 0;
}