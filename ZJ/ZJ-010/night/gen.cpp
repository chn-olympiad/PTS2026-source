#include<bits/stdc++.h>
using namespace std;
mt19937 rd(random_device{}());
int main(){
    int c=4,T=100;
    printf("%d %d\n",c,T);
    while(T--){
        int N=rd()%10+2,M=2;
        printf("%d %d\n",N,M);
        for(int i=1;i<=N;i++) printf("%d ",rd()%4);puts("");
        for(int i=1;i<=M;i++) printf("%d ",rd()%4);puts("");
    }
}