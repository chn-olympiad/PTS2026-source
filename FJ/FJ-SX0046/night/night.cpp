#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int N = 1e3+10;
int n,m,a[N],b[N],tmp[N],c,t;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        for(int i = 1;i <= n;i++)
            cin >> a[i];
        for(int i = 1;i <= m;i++)
            cin >> b[i];
        if(n == m){
            int flag = 1;
            for(int i = 1;i<= n;i++)
                flag &= (a[i]==b[i]);
            cout << (flag ? "Yes\n\n" : "No\n");
            continue;
        }
        if(m == 1){
            int sum = 0;
            for(int i = 1;i <= n;i++)
                sum = sum^a[i];
            if(sum == b[1]){
                cout <<"Yes\n";
                for(int i = 1;i <= n-m;i++)
                    cout << 1 << ' ';
                cout <<'\n';
            }else{
                cout <<"No\n";
            }
        }else if(n-m <= 20){
            int nn = n-m;
            int ff = 0;
            for(int i = 0;i < (1<<nn);i++){
                for(int j = 0;j < nn;j++){
                    tmp[j] = (i>>j)&1;
                }
                deque <int> q;
                for(int j = 1;j<= n;j++)
                    q.push_back(a[j]);
                for(int j = 0;j < nn;j++){
                    if(tmp[j]){
                        int res1 = q.back();
                        q.pop_back();
                        int res2 = q.back();
                        q.pop_back();
                        q.push_front(res1^res2);
                    }else{
                        int res1 = q.front();
                        q.pop_front();
                        int res2 = q.front();
                        q.pop_front();
                        q.push_back(res1^res2);
                    }
                }
                int flag = 1;
                for(int j = 1;j <= m;j++)
                    if(q[j-1] != b[j])
                        flag = 0;
                if(flag){
                    ff = 1;
                    cout <<"Yes\n";
                    for(int i = 1;i <= nn;i++)
                        cout << tmp[i-1]+1 << ' ';
                    cout << '\n';
                    break;
                }
            }
            if(!ff)
                cout <<"No\n";
        }else{
            int sum1 = 0,sum2 = 0;
            for(int i = 1;i <= n;i++)
                sum1 ^= a[i];
            for(int i = 1;i <= m;i++)
                sum2 ^= b[i];
            if(sum1 == sum2){
                cout <<"Yes\n";
                for(int i = 1;i <= n-m;i++)
                    cout << 1 << ' ';
                cout << '\n';
            }
            else
                cout <<"No\n";
        }
    }
    return 0;
}
