#include <bits/stdc++.h>
using namespace std;
int c,T,n,m,a[255],b[255];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin >> c >> T;
    while(T--){
        cin >> n >> m;
        for(int i = 1;i <= n;i++) cin >> a[i];
        for(int i = 1;i <= m;i++) cin >> b[i];
        if(c <= 2){
            int flag = -1;
            for(int i = 0;i < (1 << (n - m));i++){
                flag = 0;
                deque<int> q;
                for(int j = 1;j <= n;j++) q.push_back(a[j]);
                for(int j = 0;j < n - m;j++){
                    if(!((i >> j) & 1)){
                        int t = q.back();
                        q.pop_back();
                        int t2 = q.back();
                        q.pop_back();
                        q.push_front(t ^ t2);
                    }else{
                        int t = q.front();
                        q.pop_front();
                        int t2 = q.front();
                        q.pop_front();
                        q.push_back(t ^ t2);
                    }
                }
                for(int j = 1;j <= m;j++){
                    if(b[j] != q.front()){
                        flag = 1;
                        break;
                    }
                    q.pop_front();
                }
                if(!flag){
                    cout << "Yes\n";
                    for(int j = 0;j < n - m;j++) cout << (((i >> j) & 1) ? 1 : 2) << ' ';
                    cout << '\n';
                    break;
                }
            }
            if(flag == -1) cout << "Yes\n\n";
            else if(flag) cout << "No\n";
        }
    }
    return 0;
}
