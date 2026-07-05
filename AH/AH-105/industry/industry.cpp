#include<iostream>
#include<vector>
using namespace std;
int c,n,m,s,t,x,y,r,rt;int ct[100010];
struct pa{int x,y;}p[100010];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++)cin>>p[i].x>>p[i].y;
    if(p[1].x==p[2].x)rt=p[1].x;
    else if(p[1].y==p[2].x)rt=p[1].y;
    else if(p[1].x==p[2].y)rt=p[1].x;
    else rt=p[1].y;
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>x>>y>>r;
        if(c==1){
            if(x==rt){

            }
            else{

            }
        }
    }
    cout<<"Bye";
    return 0;
}
