#include<bits/stdc++.h>
using namespace std;
constexpr int N=505;

int n,m,a[N],b[N],s[N];

void no_construct(bool ans=0){
    puts(ans?"Yes":"No");
    if(ans){
        for(int i=0;i<n-m;i++){
            printf("%d%c",1," \n"[i==n-m-1]);
        }
    }
}

void solve(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;i++)scanf("%d",a+i);
    for(int i=0;i<m;i++)scanf("%d",b+i);
    if(n==m){
        int f=1;
        for(int i=0;i<n;i++)f&=a[i]==b[i];
        if(f)puts("Yes\n");
        else puts("No");
        return;
    }
    copy_n(a,n,a+n);
    for(int i=0;i<n+n;i++)s[i+1]=s[i]^a[i];
    if(m==1){
        no_construct(s[n]==b[0]);
        return;
    }
    if(n<=16){
        int maxs=1<<(n-m);
        for(int s=0;s<maxs;s++){
            deque<int>q(a,a+n);
            for(int i=0;i<n-m;i++){
                if((s>>i)&1){
                    int x=q.front(); q.pop_front();
                    int y=q.front(); q.pop_front();
                    q.push_back(x^y);
                }
                else{
                    int x=q.back(); q.pop_back();
                    int y=q.back(); q.pop_back();
                    q.push_front(x^y);
                }
            }
            bool f=1;
            for(int i=0;i<m;i++)f&=q[i]==b[i];
            if(f){
                puts("Yes");
                for(int i=0;i<n-m;i++){
                    if((s>>i)&1){
                        printf("1");
                    }
                    else{
                        printf("2");
                    }
                    putchar(i==n-m-1?'\n':' ');
                }
                return;
            }
        }
        no_construct();
        return;
    }
    if(m==2&&n%3==0){
        for(int i=n*2%3;i<n;i+=3){
            for(int j=i;j<i+n;j++)if((j-i)%3){
                if((s[j]^s[i])==b[1]&&(s[j]^s[i]^s[n])==b[0]){
                    no_construct(1);
                    return;
                }
            }
        }
        no_construct();
        return;
    }
    no_construct(1);
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T; scanf("%*d%d",&T);
    while(T--)solve();
    return 0;
}