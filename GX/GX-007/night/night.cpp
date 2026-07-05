#include<bits/stdc++.h>
using namespace std;
const int N=900;

void pre(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
}

int n,m;
int b[300],a[N],p1=300,p2;

void op(int p){
    if(p==1){
        p1+=2,p2+=1;
        a[p2]=a[p1-1]+a[p1-2];
    }
    else{
        p2-=2,p1-=1;
        a[p1]=a[p2+1]+a[p2+2];
    }
}
bool check(){
    for(int i=1;i<=m;i++){
        //cout<<a[p1+i-1]<<" "<<b[i]<<endl;
        if(a[p1+i-1]!=b[i]) return 0;
    }
    return 1;
}

int st[300],top=0;
int rest[600],retop=0;
void init(){
    p1=300;
    top=retop=0;
    cin>>n>>m;
    p2=p1+n-1;
    for(int i=1;i<=n;i++)cin>>a[i+p1-1];
    for(int i=1;i<=m;i++)cin>>b[i];
}

bool ok=0;
bool dfs(int cnt){
    if(!cnt){
        if(check()){
            cout<<"YES"<<endl;
            for(int i=1;i<=top;i++){
                cout<<st[i]<<" ";
            }
            cout<<endl;
            return 1;
        }
        return 0;
    }
    for(int i=1;i<=2;i++){
        if(ok) return ok;
        if(i==1){
            rest[++retop]=a[p1];
            rest[++retop]=a[p1+1];
            st[++top]=1;

            p1+=2,p2+=1;
            a[p2]=a[p1-1]^a[p1-2];

            ok|=dfs(cnt-1);

            p1-=2,p2-=1;

            rest[retop--]=a[p1+1];
            rest[retop--]=a[p1];
            top--;
        }
        else {
            st[++top]=2;
            rest[++retop]=a[p2];
            rest[++retop]=a[p2-1];

            p2-=2,p1-=1;
            a[p1]=a[p2+1]^a[p2+2];

            ok|=dfs(cnt-1);

            p1+=2,p2+=1;

            rest[retop--]=a[p2-1];
            rest[retop--]=a[p2];
            top--;
        }
    }
}

int main(){
    //pre();
    int c,t=1;
    //cin>>c>>t;
    while(t--){
        init();
        bool out=0;
        if(n==m){
            if(check()) cout<<"YES"<<endl<<endl;
            else cout<<"NO"<<endl;
            out=1;
        }

        ok=0;
        if(!dfs(n-m)&& !ok) cout<<"NO"<<endl;
        //cout<<check();

    }

    return 0;
}
