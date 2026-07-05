#include<bits/stdc++.h>
using namespace std;
// inline int read(){
//     int w=0;chr 
// }
const int N=505;
int n=6,m=4;
int mp[N][N];
int su[N],sv[N];
main(){
    for(int i=1;i<=n;i++) scanf("%d%d",&su[i],&sv[i]);
    for(int cas=1;cas<=n;cas++){
        int i=su[cas],j=sv[cas];
        for(int k=1;k<=n;k++){
            for(int l=1;l<=n;l++){
                if(i==k||j==k||i==l||j==l||k==l) continue;
                mp[k][l]^=1;
            }
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++) printf("%d",mp[i][j]);
        puts("");
    }
}