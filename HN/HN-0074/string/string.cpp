#include <bits/stdc++.h>
using namespace std;
int n, k, lens;
string S;
struct node{
    string cur;
    int len, cnt;
};
queue <node> q;
void bfs(){
    while(!q.empty()){
        string ncur = q.front().cur;
        int nlen = q.front().len, cntt = q.front().cnt;
        q.pop();
        if(cntt > k) continue;
        if(cntt == k){
            cout << ncur << '\n';
            break;
        }
        string v1 = "0" + ncur, v2 = "1" + ncur, v3 = ncur + "0", v4 = ncur + "1";
        int ncnt = 0, ncnt2 = 0;
        for(int i = 1; i <= nlen + 1; i++){
            if(v1.substr(0, i) < S) ncnt++;
            if(v2.substr(0, i) < S) ncnt2++;
        }
        q.push((node){v1, nlen + 1, cntt + ncnt});
        q.push((node){v2, nlen + 1, cntt + ncnt2});
        ncnt = 0, ncnt2 = 0;
        for(int i = 1; i <= nlen + 1; i++){
            if(v3.substr(nlen - i + 1, i) < S) ncnt++;
            if(v4.substr(nlen - i + 1, i) < S) ncnt2++;
        }
        q.push((node){v3, nlen + 1, cntt + ncnt});
        q.push((node){v4, nlen + 1, cntt + ncnt2});
    }
    while(!q.empty()) q.pop();
    return ;
}
void solve1(){
    int ncnt = 0;
    for(int i = 1; i < lens; i++){
        for(int j = 0; j + i - 1 < lens; j++){
            if(S.substr(j, i) < S) ncnt++;
        }
    }
    if(ncnt > k || S == "0"){
        cout << "Impossible\n";
        return ;
    }else if(ncnt == k){
        cout << S << '\n';
        return ;
    }else{
        q.push((node){S, lens, ncnt});
        bfs();
    }
    return ;
}
void solve2(){
    string v = S;
    int cnt = (1 + lens) * lens / 2 - 1;
    if(cnt > k){
        cout << "Impossible\n";
    }else if(cnt == k){
        cout << S << '\n';
    }else{
        cnt = 0;
        int cnt0 = lens;
        while(1){
            if(cnt + (2 + cnt0) * (cnt0 + 1) / 2 - 1 < k){
                v += "0";
                cnt0++;
            }else if(cnt + (1 + cnt0 + 1) * (cnt0 + 1) / 2 - 1 == k){
                v += "0";
                break;
            }else{
                v += "1";
                cnt += (1 + cnt0) * (cnt0) / 2;
                cnt0 = 1;
            }
        }
        cout << v << '\n';
    }
    return ;
}
signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int C, T;
    cin >> C >> T;
    while(T--){
        cin >> n >> k;
        cin >> S;
        lens = S.size();
        int flag1 = 0;
        for(int i = 0; i < lens; i++){
            if(S[i] == '1') flag1 = 1;
        }
        if(n <= 15 && k <= 200){
            solve1();
        }else if(!flag1){
            solve2();
        }
    }
    return 0;
}