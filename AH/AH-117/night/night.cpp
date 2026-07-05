#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,m,a[255],b[255],ok,xsum[255];
deque<int>q;
stack<int>ans;
queue<int>ans2;
void dfs(int len){
    if(len == m){
        int f;
        f = 1;
        for(int i = 1;i<=m;i++){
            int h;
            h = q.front();
            q.pop_front();
            q.push_back(h);
            if(h!=b[i]){
                f = 0;
            }
        }
        if(f){
            cout<<"Yes\n";
            ok = 1;
        }
        return;
    }
    int x,y;
    x = q.front();
    q.pop_front();
    y = q.front();
    q.pop_front();
    q.push_back(x^y);
    dfs(len-1);
    if(ok){
        ans.push(1);
        return;
    }
    q.pop_back();
    q.push_front(y);
    q.push_front(x);
    x = q.back();
    q.pop_back();
    y = q.back();
    q.pop_back();
    q.push_front(x^y);
    dfs(len-1);
    if(ok){
        ans.push(2);
        return;
    }
    q.pop_front();
    q.push_back(y);
    q.push_back(x);
}
void work(int l,int r){
    while(l+r>1){
        if(l>=2){
            l = l-2;
            r++;
            ans2.push(1);
            int h;
            h = q.front();
            q.pop_front();
            h = q.front()^h;
            q.pop_front();
            q.push_back(h);
        }else{
            r = r-2;
            l++;
            ans2.push(2);
            int h;
            h = q.back();
            q.pop_back();
            h = q.back()^h;
            q.pop_back();
            q.push_front(h);
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i = 1;i<=n;i++){
            cin>>a[i];
        }
        for(int i = 1;i<=m;i++){
            cin>>b[i];
        }
        if(m == 1){
            int sum;
            sum = 0;
            for(int i = 1;i<=n;i++){
                sum = sum^a[i];
            }
            if(sum == b[1]){
                cout<<"Yes\n";
                for(int i = 1;i<n;i++){
                    cout<<1;
                }
                cout<<"\n";
            }else{
                cout<<"No\n";
            }
        }else if(m == 2){
            for(int i = 1;i<=n;i++){
                xsum[i] = xsum[i-1]^a[i];
            }
            ok = 0;
            for(int i = 1;i<=n && !ok;i++){
                for(int j = i;j<=n && !ok;j++){
                    if(((i-1)-(n-j))%3 == 0 || (j-i+1)%3 == 0){
                        continue;
                    }
                    int x,y;
                    x = xsum[j]^xsum[i-1];
                    y = xsum[n]^x;
                    if(x == b[1] && y == b[2] || x == b[2] && y == b[1]){
                        q = deque<int>();
                        for(int i = 1;i<=n;i++){
                            q.push_back(a[i]);
                        }
                        ans2 = queue<int>();
                        int l,r;
                        l = i-1;
                        r = n-j;
                        work(l,r);
                        if(ans2.empty()){
                            if(i == 1){
                                l = j-i+1;
                                r = 0;
                            }else{
                                l = 0;
                                r = j-i+1;
                            }
                        }else if(ans2.back() == 1){
                            l = j-i+1;
                            r = 0;
                        }else{
                            l = 0;
                            r = j-i+1;
                        }
                        work(l,r);
                        if(q.front() == b[1] && q.back() == b[2]){
                            cout<<"Yes\n";
                            while(!ans2.empty()){
                                cout<<ans2.front()<<" ";
                                ans2.pop();
                            }
                            cout<<"\n";
                            ok = 1;
                            break;
                        }
                    }
                }
            }
            if(!ok){
                cout<<"No\n";
            }
            continue;
        }else if(n<=25 && m<=25){
            q = deque<int>();
            for(int i = 1;i<=n;i++){
                q.push_back(a[i]);
            }
            ok = 0;
            dfs(n);
            if(!ok){
                cout<<"No\n";
            }else{
                while(!ans.empty()){
                    cout<<ans.top()<<" ";
                    ans.pop();
                }
                cout<<"\n";
            }
        }else{
            cout<<"Yes\n";
            for(int i = 1;i<=n-m;i++){
                cout<<"1 ";
            }
            cout<<"\n";
        }
    }
    return 0;
}
