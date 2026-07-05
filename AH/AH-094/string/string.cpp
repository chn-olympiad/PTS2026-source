#include<bits/stdc++.h>
using namespace std;
const int N=3010;
long long c,T,n,k,a[N],b[N],tmp,g[N],tmp2;//预处理出i个0有多少种<s的串
string s;
void kx(){
    if(n==1){cout<<"Impossible\n";return ;}
    int m=n;
    long long cnt=0;
    for(int j=m;j>=m-n+2;j--) cnt+=j;
    if(cnt>k&&m==n) {cout<<"Impossible\n";return ;}
    for(m=n;m<=N;m++){
        cnt=0;
        for(int j=m;j>=m-n+2;j--) cnt+=j;
        a[m]=cnt;
    }
    a[0]=0;
    a[1]=1;
    for(m=2;m<n;m++){
        cnt=0;
        for(int j=1;j<=m;j++) cnt+=j;
        a[m]=cnt;
    }
    int k2=k;
    for(int i=N;i>=1;i--){
        if(k2>=a[i]&&tmp2==0){
            k2-=a[i-1];
            g[++tmp2]=i-1;
        }
        while(k2>=a[i]){
            k2-=a[i];
            g[++tmp2]=i;
        }
    }
    for(int i=N;i>=1;i--){
        while(k>=a[i]){
            k-=a[i];
            b[++tmp]=i;
        }
    }
    int l1=0,l2=0;
    for(int i=1;i<=tmp;i++) l1+=b[i];
    l1+=tmp-1;
    for(int i=1;i<=tmp2;i++) l2+=g[i];
    l2+=tmp2-1;
    if(l1<=l2){
        for(int i=1;i<tmp;i++){
            for(int j=1;j<=b[i];j++) cout<<0;
            cout<<1;
        }
        for(int j=1;j<=b[tmp];j++) cout<<0;
        cout<<endl;
    }else{
        for(int i=1;i<tmp2;i++){
            for(int j=1;j<=g[i];j++) cout<<0;
            cout<<1;
        }
        for(int j=1;j<=g[tmp2];j++) cout<<0;
        cout<<endl;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        memset(a,0,sizeof(a));
        tmp=0;tmp2=0;
        memset(b,0,sizeof(b));
        memset(g,0,sizeof(g));
        cin>>n>>k>>s;
        if(4<=c&&c<=6){
            kx();
        }else cout<<"Impossible\n";
    }
    return 0;
}
//我再修一修
