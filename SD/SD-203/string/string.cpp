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

const int N=205,K=3005;

char s[N];

bitset<K> f[K][N][2];

int a[N];

int n,k;
void calc_b(){
    for(int tot=1;tot<=min(k+1,15);tot++){
        int all=(1<<tot)-1;
        for(int l=0;l<=all;l++){
            for(int i=1;i<=tot;i++)
                a[i]=(l>>(i-1))&1;
            int sum=0;bool flag=0;
            for(int i=1;i<=tot;i++){
                for(int j=i;j<=tot;j++){
                    if(a[j]<s[j-i+1]){
                        sum+=tot-j+1;break;
                    }if(a[j]>s[j-i+1])
                        break;
                    if(j-i+1==n){
                        flag=1;
                        break;
                    }
                    sum++;
                }
            }if(sum==k&&flag==1){
                for(int i=1;i<=tot;i++)
                    pc(a[i]+'0');pc('\n');
                return;
            }
        }
    }printf("Impossible\n");
    return;
}

int F[K<<1][K<<1];
#define pb push_back

bool M2;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cerr<<(&M1-&M2)/1024.0/1024.0<<endl;
    signed c=read(),_T=read();
    while(_T--){
        n=read(),k=read();
        scanf("%s",s+1);
        for(int i=1;i<=n;i++)
            s[i]-='0';
        if(c<=3){
            calc_b();
        }else if(c<=6){
            if((n)*(n-1)/2+(n-1)>k){
                printf("Impossible\n");
                continue;
            }
            for(int i=0;i<=k*2+1;i++)
                for(int j=0;j<=k;j++)
                    F[i][j]=-1;
            F[0][0]=0;
            for(int i=k*2+1;i>=1;i--){
                int tmp;
                if(i<n)F[0][0]=0;
                if(i>=n){
                    tmp=n*(n-1)/2+(i-n+1)*(n-1);
                }else
                    tmp=i*(i+1)/2;
                if(tmp>k)
                    continue;
                for(int j=k*2+1;j>=0;j--){
                    for(int l=0;l<=k-tmp;l++)
                        if(F[j][l]!=-1)
                            F[j+i+1][l+tmp]=j;
                }
                if(i==n)
                    F[0][0]=-1;//12
            }vector<int>ans;
            for(int i=1;i<=k*2+1;i++){
                if(F[i][k]!=-1){
                    int nw=i,les=k;
                    while(nw>0){
                        int to=F[nw][les];
                        ans.pb(nw-to-1);
                        if(nw-to-1>=n){
                            int tmp=nw-to-1;
                            les-=n*(n-1)/2+(tmp-n+1)*(n-1);
                        }else
                            les-=(nw-to-1)*(nw-to)/2;
                        nw=to;
                    }
                }
            }if(ans.empty())
                printf("Impossible\n");
            else{
                bool flag=1;
                for(int i:ans){
                    if(!flag)
                        pc('1');
                    flag=0;
                    int nw=i;
                    while(nw--)
                        pc('0');
                }pc('\n');
                    
            }
        }
    }
    return 0;
}
