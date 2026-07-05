#include <bits/stdc++.h>
using namespace std;
const string NO = "Impossible";
int n,k;
string s;
int ask(string k){
    int len = k.size(),cnt = 0;
    for(int i = 0;i < len;i ++){
        string p = "";
        for(int j = i;j< len;j ++){
            p += k[j];
            if(p > s)break;
            if(p < s)cnt ++;
        }
    }
    return cnt;
}
void solve1(){
    for(int i = 0;i + n <= 15;i ++){
        for(int j = 0;i + j + n <= 15;j ++){
            for(int a = 0;a < (1 << i);a ++){
                for(int b = 0;b < (1 << j);b ++){
                    string v = "";
                    for(int k = 0;k < i;k ++){
                        if((a / (1 << k)) & 1)v += '1';
                        else v += '0';
                    }
                    v += s;
                    for(int k = 0;k< j;k ++){
                        if((b / (1 << k)) & 1)v += '1';
                        else v += '0';
                    }
                    if(ask(v) == k){
                        cout << v << "\n";
                        return ;
                    }
                }
            }
        }
    }
    cout << NO << "\n";
}
int kkk(int x){
    return (x * (x + 1) /2);
}
int f(int x){
    if(x < n)return kkk(x);
    return (kkk(x) - kkk(x - n + 1));
}
void solve2(){
    if(n == 1){
        if(k == 0)cout << s << "\n";
        else cout << NO << "\n";
        return ;
    }
    if(f(n) > k)cout << NO << "\n";
    else{
        for(int i = n;f(i) <= k;i ++){
            for(int j = 0;j <= i && f(j) + f(i) <= k;j ++){
                for(int t = 0;t <= j && f(t) + f(j) + f(i) <= k;t ++){
                    if(f(i) + f(j) + f(t)  == k){
                        string ans = "";
                        for(int k = 1;k <= i;k ++)ans += '0';
                        ans += '1';
                        for(int k = 1;k <= j;k ++)ans += '0';
                        ans += '1';
                        for(int k = 1;k <= t;k ++)ans += '0';
                        cout << ans << "\n";
                        return ;
                    }
                }
            }
        }
        cout << NO << "\n";
    }
}
void solve3(){
    if(kkk(n) > k){
        cout << NO << "\n";
        return ;
    }
    int sum = 0;
    for(int i = 0;i <= 100 && sum + (kkk(i) + (n - 1) * i) <= k;i ++){
        sum += (kkk(i) + (n - 1) * i);
        for(int j = n;j <= 100 && sum + f(j) <= k;j ++){
            sum += f(j);
            for(int t = 0;t <= 100 && sum + kkk(t) + t * (i + j) <= k;t ++){
                if(sum + kkk(t) + t * (i + j) == k){
                int a = t,b = j,c = i;
                string ans = "";
                for(int k = 1;k <= a;k ++)ans += '0';
                for(int k = 1;k <= b;k ++)ans += '1';
                for(int k = 1;k <= c;k ++)ans += '0';
                cout << ans << "\n";
                return ;
                }
            }
            sum -= f(j);
        }
        sum -= (kkk(i) + (n - 1) * i);
    }
    cout << NO << "\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin >> c >> T;
    while(T --){
        cin >> n >> k;
        cin >> s;
        bool f2 = true,f3 = true;
        for(int i = 0;i < n;i ++){
            if(s[i] == '1')f2 = false;
            else f3 = false;
        }
        if(f2)solve2();
        else if(f3)solve3();
        else if(n <= 15)solve1();
        else cout << NO << "\n";
    }
    return 0;
}