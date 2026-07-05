bool M1;
#include<bits/stdc++.h>

#define ll long long
#define pc putchar
#define gc getchar
#define pir pair<int,int>
#define plr pair<ll,ll>
#define lowbit(x) ((x)&(-(x)))

using namespace std;

ll read(){
    ll w,f=1;char c;
    while((c=gc())>'9'||c<'0')
        if(c=='-')f=-1;
    w=c-'0';
    while((c=gc())>='0'&&c<='9')
        w=w*10+c-'0';
    return w*f;
}
signed NEV[108],NE;
void print(ll x){
    if(x==0)
        pc('0');
    if(x<0)
        pc('-'),x=-x;
    while(x)
        NEV[++NE]=x%10,x/=10;
    while(NE)
        pc(NEV[NE--]+'0');
}

const int N=1350;

int a[N],b[N];

int n,m;

int upd[N];

bool flag;

void dfs(int l,int r,int d){
    if(m+d>n){
        flag=1;
        for(int i=1;i<=m;i++)
            flag&=a[l+i-1]==b[i];
        if(flag){
            printf("Yes\n");
            for(int i=1;i<d;i++)
                print(upd[i]),pc(' ');pc('\n');
        }return;
    }upd[d]=1;
    a[r+1]=a[l]^a[l+1];
    int l1=a[l],l2=a[l+1];
    l+=2;
    dfs(l,r+1,d+1);
    if(flag)
        return;
    l-=2;
    a[l]=l1,a[l+1]=l2;
    int r1=a[r],r2=a[r-1];
    a[l-1]=r1^r2;upd[d]=2;
    dfs(l-1,r-2,d+1);
    a[r]=r1,a[r-1]=r2;
}

void calc_b(){
    flag=0;
    for(int i=n+1;i<=n*2;i++)
        a[i]=a[i-n];
    dfs(n+1,2*n,1);
    if(flag==0)
        printf("No\n");
}

int f[258][258][2];
#define pb push_back
bool M2;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cerr<<(&M1-&M2)/1024.0/1024.0<<endl;
    int c=read(),_T=read();
    while(_T--){
        n=read(),m=read();
        for(int i=1;i<=n;i++)
            a[i]=read();
        for(int i=1;i<=m;i++)
            b[i]=read();
        if(n==m){
            bool flag=1;
            for(int i=1;i<=n;i++)
                flag&=a[i]==b[i];
            if(flag){
                printf("Yes\n\n");
            }else
                printf("No\n");
            continue;
        }
        if(c==1||c==2){
            calc_b();
        }else{
            for(int i=1;i<=n;i++)
                a[i]^=a[i-1];
            memset(f,0,sizeof(f));
            f[0][0][0]=f[0][0][1]=1;
            for(int i=1;i<=m;i++){
                for(int j=0;j<=n;j++){
                    if(f[i-1][j][1])
                    for(int l=4;l+j<=n;l+=3){
                        if((a[j+l]^a[j])==b[i])
                            f[i][j+l][1]=l;
                    }
                    if(f[i-1][j][0]){
                        if(b[i]==(a[j+1]^a[j])&&j+1<=n)
                            f[i][j+1][0]=f[i][j+1][1]=1;
                    }
                }
            }if(f[m][n][1]>0){
                int nw=n;
                vector<int>pos;
                bool opt=1;
                for(int i=m;i>=1;i--){
                    int len=f[i][nw][opt];
                    if(len==1)
                        opt=0;
                    nw-=len;
                    while(len>1)
                        pos.pb(2),pos.pb(2),pos.pb(1),len-=3;
                }printf("Yes\n");
                for(int i:pos)
                    print(i),pc(' ');pc('\n');
            }else{
                printf("No\n");
            }
        }
    }
    return 0;
}
