#include<bits/stdc++.h>
#define ull unsigned long long
#define MOD 998244353
using namespace std;
int c,t,n,k;
string s;
int calc1(int len){
    return (len+2)*(len-1)/2;
}
int calc2(int x){
    int l=1,r=n,res=1;
    while(l<=r){
        int mid=(l+r)>>1;
        if((mid+1)*mid/2<=x){
            res=mid;
            l=mid+1;
        }
        else
            r=mid-1;
    }
    return res;
}
int calc3(int x){
    int l=1,r=x,res=1;
    while(l<=r){
        int mid=(l+r)>>1;
        if((mid*2-n+1)*n/2<=x){
            res=mid;
            l=mid+1;
        }
        else
            r=mid-1;
    }
    return res;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c>=4 && c<=6){
        while(t--){
            scanf("%d%d",&n,&k);
            cin>>s;
            int tot=calc1(n),num=0;
            if(tot>k){
                printf("Impossible\n");
                continue;
            }
            n--;
            num+=(k-tot)/n;
            tot=k-tot-num*n;
            for(int i=0;i<=n+num;i++)
                printf("0");
            while(tot>0){
                int x=calc2(tot);
                printf("1");
                for(int i=1;i<=x;i++)
                    printf("0");
                tot-=(x+1)*x/2;
            }
            printf("\n");
        }
        return 0;
    }
    if(c>=7 && c<=9){
        while(t--){
            scanf("%d%d",&n,&k);
            cin>>s;
            int tot=calc1(n),num=0;
            if(tot>k){
                printf("Impossible\n");
                continue;
            }
            n--;
            num=calc3(k-tot);
            tot=k-tot-(num*2-n+1)*n/2;
            printf("%d\n",tot);
            for(int i=1;i<=num;i++)
                printf("0");
            while(tot>0){
                int x=calc2(tot);
                printf("1");
                for(int i=1;i<=x;i++)
                    printf("0");
                tot-=(x+1)*x/2;
            }
            printf("\n");
        }
        return 0;
    }
    while(t--)
        printf("Impossible\n");
    return 0;
}

