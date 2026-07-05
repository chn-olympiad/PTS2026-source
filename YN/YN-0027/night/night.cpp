#include<bits/stdc++.h>
using namespace std;
#define For(x,y,z) for(int x = y;x <= z;x++)

using ll = long long;
const ll mod = 998244353;
inline int read(){
    int x = 0,f = 1;char ch;
    while((ch=getchar()) < '0' || ch > '9') if(ch == '-') f = -1;
    while(ch <= '9' && ch >= '0') x = (x << 3)+(x << 1)+(ch^48),ch=getchar();
    return x*f;
}

int a[1000010],b[1000010];
int x[1000010],y[1000010];

int main(){
    ios::sync_with_stdio(0);
    cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c=read(),t=read();
    if(c == 3){
        while(t--){
            int n=read(),m=read();
            int x = 0;
            For(i,1,n){
                x ^= read();
            }
            int y=read();
            if(x == y){
                cout << "Yes\n";
                For(i,1,n-m){
                    cout << "1 ";
                }
                cout << "\n";
            }else{
                cout << "No\n";
            }
        }
    }else if(c <= 6 && c >= 4){

    }
    return 0;
}

// void dddd(){
//     while(t--){
//         int n=read(),m=read();
//         For(i,1,n){
//             a[i]=read();
//             x[i] = x[i-1]^a[i];
//         }
//         for(int i = n;i >= 1;i--){
//             y[i] = y[i+1]^a[i];
//         }
//         For(i,1,m){
//             b[i]=read();
//         }
//         if(n == m){
//             int fl = 1;
//             For(i,1,n){
//                 if(a[i] != b[i]){
//                     fl = 0;
//                     break;
//                 }
//             }
//             if(fl) cout << "Yes\n\n";
//             else cout << "No\n";
//             continue;
//         }
//         int fl = 0,res = 0;
//         For(i,1,n-m+2){
//             int fl1 = 1;
//             For(j,1,m-1){
//                 if(a[i+j-1] != b[j]){
//                     fl1 = 0;
//                     break;
//                 }
//             }
//             int fl2 = 1;
//             For(j,1,m-1){
//                 if(a[i+j-1] != b[j+1]){
//                     fl2 = 0;
//                     break;
//                 }
//             }
//             if(fl1) cerr << i << endl;
//             if(fl2) cerr << i << "LLL\n";
//             if(fl1 && x[i-1]^y[i+m-1]^b[m] == 0 && ((i-1)-(n-(i+m-1)+1)+3*n)%3 == 2){
//                 fl = i,res = 1;
//                 break;
//             }
//             if(fl2 && x[i-1]^y[i+m-1]^b[1] == 0 && ((i-1)-(n-(i+m-1)+1)+3*n)%3 == 1){
//                 fl = i,res = 2;
//                 break;
//             }
//         }
//         if(fl == 0) cout << "No\n";
//         else{
//             cout << "Yes\n";
//             deque<pair<int,int> > q;
//             For(i,1,n){
//                 q.push_back({a[i],i});
//             }
//             For(i,1,n-m){
//                 auto d1 = q.front();q.pop_front();
//                 auto d2 = q.front();q.pop_front();
//                 if(q.front().second <= i){
//                     cout << "1 ";
//                     q.push_back({d1.first^d2.first,0});
//                 }else{
//                     q.push_front(d2);
//                     q.push_front(d1);
//                     cout << "2 ";
//                     auto s1 = q.back();q.pop_back();
//                     auto s2 = q.back();q.pop_back();
//                     q.push_front({s1.first^s2.first,0});
//                 }
//             }
//             cout << "\n";
//         }
//         cerr << "\n";
//     }
// }