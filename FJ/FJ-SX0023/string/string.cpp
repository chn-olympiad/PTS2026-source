#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Mbe;
const int N=2e5+10;
int c;

int a[N],b[N];

bool check(int n,int m,int k){
    int flag=0,cnt=0;
    for(int l=1;l<=m;l++){
        for(int i=1;i<=m;i++){
            int r=l+i-1; if(r>m) break;
            for(int j=l;j<=r;j++){
                if(a[j-l+1]>b[j]){
                    cnt++; break;
                }else if(a[j-l+1]<b[j]){
                    break;
                }else if(j-l+1==n){
                    flag=1;
                }

                if(j==r&&i<n){
                    cnt++;
                }
            }
            //if(cnt>k) return false;
        }
    }
    //for(int i=1;i<=m;i++) cout<<b[i]; cout<<"\n";
    //cout<<"cnt = "<<cnt<<"\n";
    //cout<<flag<<"\n";
    return (cnt==k)&flag;
}

int cnt=0;
int tmpd[20];
int bestd[20],best=1e9;
void dfs(int t,int k){
    //cout<<k<<" "<<cnt<<" "<<best<<"\n";
    if(cnt>=best) return;
    if(k==0){
        //cout<<"OK, "<<cnt<<"\n";
        if(cnt<best){
            best=cnt;
            for(int i=0;i<=9;i++) bestd[i]=tmpd[i];
        }
        return;
    }
    if(k>min(t*10,t*10)){
        cnt++; tmpd[0]++; dfs(t,k-t);
        cnt--; tmpd[0]--;
    }else{
        if(k>=t){
            tmpd[0]++; cnt++;
            dfs(t,k-t);
            tmpd[0]--; cnt--;
        }
        for(int i=9;i>=0;i--){
            if(k>=i*(i+1)/2){
                tmpd[i]++; cnt+=i+1;
                dfs(t,k-i*(i+1)/2);
                tmpd[i]--; cnt-=i+1;
            }
        }
    }
}

void fake_main(){
    if(c<=3){
        int n,k; cin>>n>>k;
        for(int i=1;i<=n;i++){
            char ch; cin>>ch;
            a[i]=ch-'0';
        }
        for(int i=1;i<=15;i++){
            for(int j=0;j<(1<<i);j++){
                for(int r=0;r<i;r++){
                    if(j&(1<<r)) b[r+1]=1;
                    else b[r+1]=0;
                }
                b[i+1]=-1;
                if(check(n,i,k)){
                    for(int r=1;r<=i;r++){
                        cout<<b[r];
                    }cout<<"\n";
                    return;
                }
            }
        }
        cout<<"Impossible\n";
        return;
    }else if(c<=6){
        int n,k; cin>>n>>k;
        for(int i=1;i<=n;i++){
            char ch; cin>>ch;
            a[i]=ch-'0';
        }

        if(n*(n+1)/2-1>k){
            cout<<"Impossible\n";
            return;
        }

        if(n==1){
            if(k==0) cout<<"0\n";
            else cout<<"Impossible\n";
            return;
        }

        for(int i=1;i<=n;i++) cout<<0;
        k-=n*(n+1)/2-1;

        best=1e9;
        dfs(n-1,k);
        for(int i=1;i<=bestd[0];i++) cout<<0;
        for(int i=1;i<=9;i++){
            for(int j=1;j<=bestd[i];j++){
                cout<<1;
                for(int r=1;r<=i;r++) cout<<0;
            }
        }

        cout<<"\n";
    }
}

bool Med;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cerr<<(&Med-&Mbe)/1048576.0<<"MB\n";
    int t; cin>>c>>t;
    while(t--) fake_main();
    cerr<<clock()*1.0/CLOCKS_PER_SEC*1000<<" ms";
}
