#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int cs,T;

int n,m,a[N],b[N],c[N << 2];
void init(){
    scanf("%d%d",&n,&m);
    for(int i = 1; i <= n; i++) scanf("%d",&a[i]);
    for(int i = 1; i <= m; i++) scanf("%d",&b[i]);
}
bool chk(int S){
    int hd = n + 1,tl = n + n;
    memset(c,0,sizeof(c));
    for(int i = 1; i <= n; i++) c[n + i] = a[i];
    for(int i = 0; i < (n - m); i++){
        if(S & (1 << i)){
            c[tl + 1] = c[hd] ^ c[hd + 1];
            hd += 2,tl += 1; // case 1
        }else{
            c[hd - 1] = c[tl] ^ c[tl - 1];
            tl -= 2,hd -= 1; // case 2
        }
    }
    for(int i = hd,j = 1; i <= tl && j <= m; i++,j++){
        if(c[i] != b[j]) return false;
    }
    return true;
}
void work(int cs){
    init();
    if(cs < 3){
        for(int S = 0; S < (1 << (n - m)); S++){
            if(chk(S)){
                printf("Yes\n");
                for(int i = 0; i < (n - m); i++){
                    if(S & (1 << i)) printf("1 ");
                    else printf("2 ");
                }
                printf("\n");
                return;
            }
        }
        printf("No\n");
        return;
    }
    if(cs == 3){
        int s = 0;
        for(int i = 1; i <= n; i++) s ^= a[i];
        if(s == b[m]){
            printf("Yes\n");
            for(int i = 0; i < (n - m); i++) printf("1 ");
        }else printf("No\n");
    }
    // if(cs > 3 && cs < 7){
    //     int sum = 0,s;
    //     for(int i = 1; i <= n; i++) sum ^= a[i];
    //     for(int i = 1; i <= n; i++) 
    // }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&cs,&T);
    while(T--) work(cs);
}
// g++ /home/noilinux/FJ-SX0079/night/night.cpp -o /home/noilinux/FJ-SX0079/night/night -std=gnu++14 -O2 -static
// ./home/noilinux/FJ-SX0079/night/night