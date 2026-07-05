#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int x,y;
void init(int c,int t){
    int n,m,k,p;
    std::vector<int> u;
    std::vector<int> v;
    while(t--){
        scanf("%d%d%d%d",&n,&m,&k,&p);
        for(int i=1;i<=m;i++){
            int x,y;
            scanf("%d%d",&x,&y);
            u.push_back(x);
            v.push_back(y);
        }
        starmap(n,m,k,p,u,v);
    }
}
void report(int c){
    int a=x*(x-1)/2;
    int b=a-c;
    int t=b%y;
    if(t%2==0&&y%2==0){
        printf("%d ",a);
    }else{
        printf("%d ",a-t);
    }
}
void invert(std::vector<int>s){
    printf("1\n");
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    x=n;y=k;
    report(m);
    invert(std::vector<int>{3, 4});
}
int main(){
    freopen("starmap.in","r",stdin);
    freopen("starmap.out","w",stdout);
    int c,t;
    cin>>c>>t;
    init(c,t);
    return 0;
}
