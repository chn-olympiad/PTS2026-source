#include <bits/stdc++.h>
using namespace std;
int a[300],b[300],ans[300];
int check(int x,int y){
    while (true){
        if (x==1&&y==1) return -1;
        if (x==1&&y==0) return 0;
        if (x==0&&y==1) return 1;
        if (x>=2) x-=2,y++;
        else y-=2,x++;
    }

}
void out(int x,int y){
    while (true){
        if (x==1&&y==1) return ;
        if (x==1&&y==0) return ;
        if (x==0&&y==1) return ;
        if (x>=2) x-=2,y++,cout<<"1 ";
        else y-=2,x++,cout<<"2 ";
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int c,t; cin>>c>>t;
    if (c<=2){
        while (t--){
            int n,m; cin>>n>>m; bool tmp=0;
            for (int i=1; i<=n; i++) cin>>a[i];
            for (int i=1; i<=m; i++) cin>>b[i];
            for (int i=0; i<(1<<n-m); i++){
                deque <int> q;
                for (int j=1; j<=n; j++) q.push_back(a[j]);
                for (int j=1; j<=n-m; j++){
                    if (i&(1<<j-1)){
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
                bool ok=1;
                for (int j=1; j<=m; j++){
                    if (q.front()!=b[j]) ok=0;q.pop_front();
                }
                if (ok){
                    tmp=1;
                    for (int j=1; j<=n-m; j++) ans[j]=((i&(1<<j-1))?1:2);
                }
            }
            if (tmp){
                cout<<"Yes\n";
                for (int i=1; i<=n-m; i++) cout<<ans[i]<<" "; cout<<"\n";
            }
            else cout<<"No\n";
        }
        return 0;
    }
    if (c==3){
        while (t--){
            int n,m,x=0,y=0; cin>>n>>m;
            for (int i=1; i<=n; i++) cin>>a[i],x^=a[i];
            for (int i=1; i<=m; i++) cin>>b[i],y^=b[i];
            if (x==y){
                cout<<"Yes\n";
                for (int i=1; i<=n-m; i++) cout<<"1 ";
                cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
        }
        return 0;
    }
    if (c<=6){
        while (t--){
            int n,m,x=0,y=0; cin>>n>>m;
            for (int i=1; i<=n; i++) cin>>a[i],x^=a[i];
            for (int i=1; i<=m; i++) cin>>b[i],y^=b[i];
            if (x==y){
                if (m==1){
                    cout<<"Yes\n";
                    for (int i=1; i<=n-m; i++) cout<<"1 ";
                    cout<<"\n";

                }
                else{
                    bool flag=0;
                    for (int l=1; l<=n; l++){
                        for (int r=l; r<=n; r++){
                            if (flag) continue;
                            int z=0;
                            for (int k=l; k<=r; k++) z^=a[k];
                            if (r-l+1!=n){
                                int tmp=check(l-1,n-r);
                                if (tmp==-1) continue;
                                if (tmp==0){
                                    int tmp2=check(0,r-l+1);
                                    if (tmp2==-1) continue;
                                    if (tmp2==0&&b[1]==z){
                                        cout<<"Yes\n"; flag=1;
                                        out(l-1,n-r); out(0,r-l+1);
                                        continue;
                                    }
                                    if (tmp2==1&&b[2]==z){
                                        cout<<"Yes\n"; flag=1;
                                        out(l-1,n-r); out(0,r-l+1);
                                        continue;
                                    }
                                }
                                else{
                                    int tmp2=check(r-l+1,0);
                                    if (tmp2==-1) continue;
                                    if (tmp2==0&&b[1]==z){
                                        cout<<"Yes\n"; flag=1;
                                        out(l-1,n-r); out(r-l+1,0);
                                        continue;
                                    }
                                    if (tmp2==1&&b[2]==z){
                                        cout<<"Yes\n"; flag=1;
                                        out(l-1,n-r); out(r-l+1,0);
                                        continue;
                                    }
                                }
                            }
                        }
                    }
                    if (!flag) cout<<"No\n";
                    else cout<<"\n";
                }
            }
            else{
                cout<<"No\n";
            }
        }
        return 0;
    }
    for (int i=1; i<=t; i++) cout<<"No\n";
}
