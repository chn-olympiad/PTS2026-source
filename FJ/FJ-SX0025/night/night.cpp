#include<bits/stdc++.h>
using namespace std;
const int N=250;
int n,m;
int a[N+2],b[N+2];
int op[N+2];
bool check(){
    deque<int> t;
    for(int i=1;i<=n;i++) t.push_back(a[i]);
    for(int i=1;i<=n-m;i++){
        if(op[i]==1){
            int x=t.front();
            t.pop_front();
            int y=t.front();
            t.pop_front();
            t.push_back(x^y);
        }
        else{
            int x=t.back();
            t.pop_back();
            int y=t.back();
            t.pop_back();
            t.push_front(x^y);
        }
    }
    for(int i=1;i<=m;i++){
        if(t.front()!=b[i]) return false;
        t.pop_front();
    }
    return true;
}
bool dfs(int i){
    if(i==n-m+1){
        if(check()){
            return true;
        }
        return false;
    }
    op[i]=1;
    if(dfs(i+1)) return true;
    op[i]=2;
    if(dfs(i+1)) return true;
    return false;
}
void solve(){
    if(!dfs(1)){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<op[i]<<" ";
    cout<<"\n";
}
void solve1(){
    int temp=0;
    for(int i=1;i<=n;i++) temp^=a[i];
    if(temp!=b[1]){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<"1 ";
    cout<<"\n";
}
void solve2(){
    int sum=0;
    for(int i=1;i<=n;i++) sum^=a[i];
    if(sum!=(b[1]^b[2])){
        cout<<"No\n";
        return;
    }
    int temp=0;
    for(int i=1;i<=n;i++){
        temp^=a[i];
        if(temp!=b[1]) continue;
        if(i%3==0||(n-i)%3==0) continue;
        int x=i%3-1,y=(n-i)%3-1;
        if(x^y) continue;
        cout<<"Yes\n";
        x=i,y=(n-i);
        while(x>3){
            cout<<"1 1 2 ";
            x-=3;
        }
        while(y>3){
            cout<<"2 2 1 ";
            y-=3;
        }
        if(x==2&&y==2) cout<<"1 1 ";
        cout<<"\n";
        return;
    }
    for(int i=1;i<=n;i++){
        temp^=a[i];
        if(temp!=b[2]) continue;
        if(i%3==0||(n-i)%3==0) continue;
        int x=i%3-1,y=(n-i)%3-1;
        if(x^y^1) continue;
        cout<<"Yes\n";
        x=i,y=(n-i);
        while(x>3){
            cout<<"1 1 2 ";
            x-=3;
        }
        while(y>3){
            cout<<"2 2 1 ";
            y-=3;
        }
        if(x==2) cout<<"1 ";
        else cout<<"2 ";
        cout<<"\n";
        return;
    }
    int t1=0;
    for(int i=1;i<=n;i++){
        t1^=a[i];
        int t2=0;
        for(int j=n;j>i;j--){
            t2^=a[j];
            if((t1^t2)!=b[1]) continue;
            int x=i%3,y=(n-j+1)%3,z=(j-i-1)%3-1;
            if(x==y) continue;
            int temp=(x-y+3)%3-1;
            if(temp^z) continue;
            cout<<"Yes\n";
            x=i,y=n-j+1,z=j-i-1;
            while(x>3){
                cout<<"1 1 2 ";
                x-=3;
            }
            while(y>3){
                cout<<"2 2 1 ";
                y-=3;
            }
            while(x>1||y>1){
                if(x>1){
                    cout<<"1 ";
                    x-=2;
                    y++;
                }
                else{
                    cout<<"2 ";
                    y-=2;
                    x++;
                }
            }
            while(z>3){
                if(temp) cout<<"1 1 2 ";
                else cout<<"2 2 1 ";
                z-=3;
            }
            if(temp) cout<<"1 ";
            cout<<"\n";
            return;
        }
    }
    t1=0;
    for(int i=1;i<=n;i++){
        t1^=a[i];
        int t2=0;
        for(int j=n;j>i;j--){
            t2^=a[j];
            if((t1^t2)!=b[2]) continue;
            int x=i%3,y=(n-j+1)%3,z=(j-i-1)%3-1;
            if(x==y) continue;
            int temp=(x-y+3)%3-1;
            if(temp^z^1) continue;
            cout<<"Yes\n";
            x=i,y=n-j+1,z=j-i-1;
            while(x>3){
                cout<<"1 1 2 ";
                x-=3;
            }
            while(y>3){
                cout<<"2 2 1 ";
                y-=3;
            }
            while(x>1||y>1){
                if(x>1){
                    cout<<"1 ";
                    x-=2;
                    y++;
                }
                else{
                    cout<<"2 ";
                    y-=2;
                    x++;
                }
            }
            while(z>3){
                if(temp) cout<<"1 1 2 ";
                else cout<<"2 2 1 ";
                z-=3;
            }
            if(!temp) cout<<"1 ";
            cout<<"\n";
            return;
        }
    }
    cout<<"No\n";
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(m==1) solve1();
        else if(c>=3&&c<=6) solve2();
        else solve();
    }
    return 0;
}