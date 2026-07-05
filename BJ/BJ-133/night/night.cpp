#include<bits/stdc++.h>
using namespace std;

const int N = 255;
int c,t;
int n,m;
int a[N],b[N];
deque<int>q;
void sol(){
    cin >> n >> m;
    for(int i = 1;i <= n;i++){
        cin >> a[i];
    }
    for(int i = 1;i <= m;i++){
        cin >> b[i];
    }
    if(c <= 2){
        for(int i = 0;i < (1<<n-m);i++){
            q.clear();
            for(int j = 1;j <= n;j++){
                q.push_back(a[j]);
            }
            for(int j = 0;j < n-m;j++){
                if((i>>j)&1){
                    int s = q[0]^q[1];
                    q.pop_front(),q.pop_front();
                    q.push_back(s);
                }
                else{
                    int s = q.back();
                    q.pop_back();
                    s ^= q.back();
                    q.pop_back();
                    q.push_front(s);
                }
            }
            bool fl = 1;
            for(int j = 1;j <= m;j++){
                if(b[j] != q[j-1]){
                    fl = 0;
                    break;
                }
            }
            if(fl){
                cout << "Yes" << endl;
                for(int j = 0;j < n-m;j++){
                    if((i>>j)&1){
                        cout << 1;
                    }
                    else{
                        cout << 2;
                    }
                    cout << " ";
                }
                cout << endl;
                return;
            }
        }
        cout << "No" << endl;
    }
    if(c == 3){
        int yi = 0;
        for(int i = 1;i <= n;i++){
            yi ^= a[i];
        }
        if(yi == b[1]){
            cout << "Yes" << endl;
            for(int i = 1;i <= n-1;i++){
                cout << 1 << " ";
            }
        }
        else{
            cout << "No";
        }
        cout << endl;
        return;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> t;
    while(t--){
        sol();
    }
}
