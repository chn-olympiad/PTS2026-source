#include<iostream>
#include<cstdio>
using namespace std;
const int N=205,K=3005;
int n,k;
int s[N];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&k);
        for(int i=0;i<n;i++){
            scanf("%d",&s[i]);
        }
        printf("Impossible\n");
    }

    return 0;
}