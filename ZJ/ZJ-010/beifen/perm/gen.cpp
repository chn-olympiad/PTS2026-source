#include<bits/stdc++.h>
using namespace std;
mt19937 rd(random_device{}());
const int maxn=30005;
int P[maxn];
int main(){
    int T=10000;
    printf("0 %d\n",T);
    while(T--){
        int N=rd()%99+2;
        printf("%d\n",N);
        for(int i=1;i<=N;i++) P[i]=i-1;
        shuffle(P+1,P+1+N,rd);
        for(int i=1;i<=N;i++) printf("%d%c",P[i],i==N?'\n':' ');
    }
}