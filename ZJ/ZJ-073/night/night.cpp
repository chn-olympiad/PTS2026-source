#include<bits/stdc++.h>
#define For(i,il,ir) for(int i=(il);i<=(ir);i++)
#define Rof(i,ir,il) for(int i=(ir);i>=(il);i--)
using namespace std;
const int maxn=255;

int n,m;
int a[maxn],b[maxn];

int c[50];
bool check(int S)
{
    For(i,1,n) c[19+i]=a[i];
    int l=20,r=n+19;
    For(i,1,n-m){
        if(S>>(i-1)&1){
            c[--l]=(c[r]^c[r-1]);
            r-=2;
        }else{
            c[++r]=(c[l]^c[l+1]);
            l+=2;
        }
    }
    for(int i=l,j=1;i<=r;i++,j++)
        if(c[i]!=b[j])
            return false;
    return true;
}
void solve1()
{
    scanf("%d%d",&n,&m);
    For(i,1,n) scanf("%d",&a[i]);
    For(i,1,m) scanf("%d",&b[i]);

    if(n==m){
        For(i,1,n)
            if(a[i]!=b[i]){
                printf("No\n");
                return;
            }
        printf("Yes\n");
        printf("\n");
        return;
    }

    For(S,0,(1<<n-m)-1){
        if(check(S)){
            printf("Yes\n");
            For(i,1,n-m){
                printf("%d ",(S>>(i-1)&1)+1);
            }printf("\n");
            return;
        }
    }
    printf("No\n");
}

void solve2()
{
    int sum=0;
    scanf("%d%d",&n,&m);
    For(i,1,n) scanf("%d",&a[i]),sum^=a[i];
    For(i,1,m) scanf("%d",&b[i]);

    if(sum!=b[1]) printf("No\n");
    else{
        printf("Yes\n");
        For(i,1,n-1) printf("1 ");
        printf("\n");
    }
}

vector<int> opt;
bool check(int x,int y,int f){
    opt.clear();
    while(x>=4) opt.push_back(1),opt.push_back(2),x-=3;
    while(y>=4) opt.push_back(2),opt.push_back(1),y-=3;
    if(x==1 && y==1) return f==0;
    else if(x==1 && y==2){
        opt.push_back(2);
        return f==1;
    }
    else if(x==1 && y==3) return false;
    else if(x==2 && y==1){
        opt.push_back(1);
        return f==1;
    }
    else if(x==2 && y==2){
        opt.push_back(1),opt.push_back(1);
        return f==0;   
    }
    else if(x==2 && y==3) return false;
    else if(x==3 && y==1) return false;
    else if(x==3 && y==2) return false;
    else if(x==3 && y==3) return false;
    else return false;
}
void print(){
    for(int v:opt) printf("%d ",v);
}
void solve3()
{
    scanf("%d%d",&n,&m);
    For(i,1,n) scanf("%d",&a[i]),a[i]=a[i]^a[i-1];
    For(i,1,m) scanf("%d",&b[i]);

    if(a[n]!=b[m]){
        printf("No\n");
        return;
    }
    For(i,1,n-1){
        if(a[i]==b[1] && check(i,n-i,0) || a[i]==b[2] && check(i,n-i,1)){
            printf("Yes\n");
            print(); printf("\n");
            return;
        }
    }
    For(i,2,n){
        For(j,i,n-1) For(w,0,1){
            if((a[j]^a[i-1])==b[w+1]){
                if((i-1)%2==0 && check(j-i+1,n-j+(i-1)/2,w)){
                    printf("Yes\n");
                    For(k,1,(i-1)/2) printf("1 ");
                    print(); printf("\n");
                    return;
                }
                if((n-j)%2==0 && check(i-1+(n-j)/2,j-i+1,w^1)){
                    printf("Yes\n");
                    For(k,1,(n-j)/2) printf("2 ");
                    print(); printf("\n");
                    return;
                }
            }
        }
    }
    printf("No\n");
}

void trk(){
    scanf("%d%d",&n,&m);
    For(i,1,n) scanf("%d",&a[i]),a[i]=a[i]^a[i-1];
    For(i,1,m) scanf("%d",&b[i]),b[i]=b[i]^b[i-1];
    if(a[n]!=b[m]) printf("No\n");
    else{
        printf("Yes\n");
        For(i,1,n-m) printf("1 ");
        printf("\n");
    }
}

signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T; scanf("%d%d",&c,&T);
    if(c<=2){
        while(T--) solve1();
    }else if(c==3){
        while(T--) solve2();
    }else if(c<=6){
        while(T--) solve3();
    }else{
        while(T--) trk();
    }
    return 0;
}