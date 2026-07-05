#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k,a[205],ans[205];
bool flag;
void dfs(int now,int m){
    if(now==m+1){
        bool ok;
        for(int i=1;i+n-1<=m;i++){
            ok=true;
            for(int j=i;j<=i+n-1;j++){
                if(ans[j]!=a[j-i+1]){
                    ok=false;
                    break;
                }
            }
            if(ok) break;
        }
        if(!ok) return;
        int cnt=0;
        //for(int i=1;i<=m;i++) cout<<ans[i]<<' ';
        //cout<<'\n';
        for(int i=1;i<=m;i++){
            for(int j=i;j<=m;j++){
                int tmp=1;
                for(int k=i;k<=j;k++){
                    if(ans[k]<a[k-i+1]||tmp==2) tmp=2;
                    else if(ans[k]>a[k-i+1]){
                        tmp=0;
                        break;
                    }
                    if(k-i+1==n){
                        if(tmp==1) tmp=0;
                        break;
                    }
                }
                if(tmp){
                    cnt++;
                    //cout<<i<<' '<<j<<'\n';
                }else break;
            }
        }
        //cout<<'\n';
        if(cnt==k){
            flag=true;
            for(int i=1;i<=m;i++) cout<<ans[i];
            cout<<'\n';
        }
        return;
    }
    ans[now]=0;
    dfs(now+1,m);
    if(flag) return;
    ans[now]=1;
    dfs(now+1,m);
}
int f(int x,bool flag){
    int tmp,cnt=0;
    while(x){
        cnt++;
        tmp=1;
        if(flag) cout<<1;
        while(x>=tmp){
            x-=tmp;
            tmp++;
            cnt++;
            if(flag) cout<<0;
        }
    }
    return cnt;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        for(int i=1;i<=n;i++){
            char c;
            cin>>c;
            a[i]=(c^48);
        }
        if(c>=1&&c<=3){
            flag=false;
            for(int i=n;i<=15;i++){
                dfs(1,i);
                if(flag) break;
            }
            if(!flag) cout<<"Impossible\n";
            continue;
        }if(c>=4&&c<=6){
            int tmp=n;
            k-=n*(n-1)/2+(n-1);
            if(k<0){
                cout<<"Impossible\n";
                continue;
            }
            tmp+=k/(n-1);
            k%=(n-1);
            if(tmp-1+f(k+n-1,false)<tmp+f(k,false)){
                tmp--;
                while(tmp--) cout<<0;
                f(k+n-1,true);
                cout<<'\n';
            }else{
                while(tmp--) cout<<0;
                f(k,true);
                cout<<'\n';
            }
        }
    }
    return 0;
}
