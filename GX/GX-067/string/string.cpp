
#include<bits/stdc++.h>
#define ll long long
#define vi vector<int>
using namespace std;

const int maxn = 3010;
const int INF = 1000000;

struct Item{
    int val, cost;
};
vector<Item> arr;

int n, k, t;
int Str[maxn];
int switcher = 0;
int dp[maxn];
int ct[maxn];
int step[maxn];
bool appear_0 = 0, appear_1 = 0;
string s;

void prt(int num, int time){
    for(int i = 1; i <= time; i++) cout << num;
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> t >> t;
    while(t--){
        memset(ct, 0, sizeof(ct));
        
        switcher = 0, appear_0 = 0, appear_1 = 0;
        arr.clear();

        cin >> n >> k;
        cin >> s;
        for(int i = 0; i < n; i++){
            int temp = s[i] - '0';

            if(temp == 1) appear_1 = 1;
            else appear_0 = 1;
            Str[i] = temp;
        }

        if(appear_0 == 1 && appear_1 == 0){
            if(n == 1){
                cout << "Impossible\n";
                continue;
            }

            int selfSum = (n + 1) * n / 2 - 1;
            if(selfSum > k){
                cout << "Impossible\n";
                continue;
            }
            prt(0, n);
            // for(int i = 1; i <= n; i++) cout << '0';
            k -= selfSum;

            for(int i = 1, tot = 0; i < n; i++){
                tot += i;
                arr.push_back({tot, i + 1});
            }
            arr.push_back({n - 1, 1});

            for(int i = 1; i <= k; i++)
                dp[i] = INF;
            dp[0] = 0;
            for(int i = 1; i <= k; i++)
                for(int j = 0; j < n; j++){
                    int v = arr[j].val, c = arr[j].cost;
                    if(i >= v){
                        if(dp[i] > dp[i - v] + c){
                            step[i] = j, dp[i] = dp[i - v] + c;
                        }
                    }
                }
            int p = 0;

            for(int i = k; i; ){
                ct[arr[step[i]].cost]++;
                i -= arr[step[i]].val;
            }

            prt(0, ct[1]);
            for(int i = 2; i <= n; i++){
                while(ct[i]--){
                    cout << 1;
                    prt(0, i - 1);
                }
            }
            cout << '\n';
            // int cnt0 = k / (n - 1);
            // k %= (n - 1);
            // prt(0, cnt0);
            // // for(int i = 1; i <= cnt0; i++) cout << '0';
            // int last = ((n - 2 + 1) * (n - 2) / 2);
            // int cnt = n - 2;
            // while(k){
            //     if(k >= last){
            //         cout << 1;
            //         prt(0, cnt);
            //         k -= last;
            //     }
            //     else{
            //         last -= cnt;
            //         cnt --;
            //     }
            //     if(k < 0 || cnt < 0 || last < 0){
            //         cout << "ERROR\n";
            //         break;
            //     }
            // }
        }

    }
    cout << '\n';
}
