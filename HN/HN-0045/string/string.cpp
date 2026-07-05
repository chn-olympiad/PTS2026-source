#include<bits/stdc++.h>
using namespace std;
int n,k,f,a[201],b[201],ans[201],ans1[501],ans2[501];
void check(int x){
    int flag=0;
    for(int i=1;i<=x;i++){
        int op=0;
        for(int j=1;i+j-1<=x,j<=n;j++)
            if(a[j]!=b[i+j-1]){
                op=1;break;
            }
        if(op==0){
            flag=1;
            break;
        }
    }
    if(flag==0) return;
    flag=0;
    for(int i=1;i<=x;i++){
        int op=0;
        for(int j=1;i+j-1<=x,j<=n;j++){
            if(a[j]==b[i+j-1]){
                if(j!=n) flag++;
                continue;
            }
            else if(a[j]<b[i+j-1]) break;
            else{
                flag+=(x-i-j+2);
                break;
            }
        }
        if(flag>k) return;
    }
    if(flag==k){
        if(x>=f) return;
        f=x;
        for(int i=1;i<=x;i++) ans[i]=b[i];
        return;
    }
    return;
}
void dfs(int x){
    if(x>f) return;
    if(x>n) check(x-1);
    if(x==16) return;
    for(int i=0;i<=1;i++){
        b[x]=i;
        dfs(x+1);
    }
    return;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>k;f=0;
        for(int i=1;i<=n;i++){
            char c;
            cin>>c;
            a[i]=c-'0';
        }
        if(c<=3){
            dfs(1);
            if(f==0) cout<<"Impossible\n";
            else{
                for(int i=1;i<=f;i++) cout<<ans[i];
                cout<<"\n";
            }
        }
        else if(c<=6){
            if(n==1){
                if(k==0) cout<<"0\n";
                else cout<<"Impossible\n";
            }
            k-=((n+1)*n/2-1);
            if(k<0){
                cout<<"Impossible\n";
                continue;
            }
            else if(k==0){
                for(int i=1;i<=n;i++) cout<<'0';
                cout<<"\n";
                continue;
            }
            else{
                int x1=0,x2=0;
                for(int i=1;i<=n;i++){
                    ans1[++x1]=0;
                    ans2[++x2]=0;
                }
                int k1=k,k2=k;
                while(k1>=n-1) ans1[++x1]=0,k1-=(n-1);
                if(k1){
                    ans1[++x1]=1;
                    int now=1;
                    while(k1){
                        if(k1>=now) ans1[++x1]=0,k1-=now;
                        else ans1[++x1]=1,now=0;
                        now++;
                    }
                }
                while(k2>=2*(n-1)) ans2[++x2]=0,k2-=(n-1); 
                if(k2){
                    ans2[++x2]=1;
                    int now=1;
                    while(k2){
                        if(k2>=now) ans2[++x2]=0,k2-=now;
                        else ans2[++x2]=1,now=0;
                        now++;
                    }
                }
                if(x1>x2) for(int i=1;i<=x2;i++) cout<<ans2[i];
                else for(int i=1;i<=x1;i++) cout<<ans1[i];
                cout<<"\n";
            }
        }
    }
    return 0;
}