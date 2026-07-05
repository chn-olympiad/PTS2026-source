#include<bits/stdc++.h>
using namespace std;

mt19937 mt_rand(random_device{}());
inline int rand(int l,int r){
    return uniform_int_distribution<int>(l,r)(mt_rand);
}

int main(){
    int T=100;
    printf("0 %d\n",T);
    while(T--){
        int n=rand(1,20),k=rand(1,100);
        printf("%d %d\n",n,k);
        for(int i=1;i<=n;i++)printf("%d",rand(0,1));
        puts("");
    }
    return 0;
}