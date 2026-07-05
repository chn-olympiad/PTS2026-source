#include <iostream>
using namespace std;
int c, t;
int n, kkk;
string ss;
int cmp(string s1, string s2){
    for(int i = 0;i < min(s1.length(), s2.length());i++){
//        cout << "cmp:::" << (s1[i] < s2[i]) << '\n';
        if(s1[i] < s2[i]) return -1;
        else if(s1[i] > s2[i]) return 1;
    }
    if(s1.length() < s2.length()) return -1;
    if(s1.length() > s2.length()) return 1;
    return 0;
}
string jie(int l, int r, string s){
    string ss = "";
    for(int i = l;i <= r;i++){
        ss += s[i];
    }
    return ss;
}
bool ch(int p, int l, string ss, int kkk){
    string s = "";
    for(int i = 0;i < l;i++){
        s.push_back(((p >> i) & 1) + '0');
    }
    int cnt = 0, fl = 0;
    for(int p = 0;p < s.length();p++){
        for(int q = p;q < s.length();q++){
            string sss = jie(p, q, s);
            if(cmp(sss, ss) == 0) fl = 1;
            else if(cmp(sss, ss) == -1) cnt++;
//            cout << "::::::::::;" << sss << ' ' << ss << ' ' << cmp(sss, ss) << '\n';
        }
    }
//    cout << s << ' ' << cnt << ' ' << fl << '\n';
    return ((cnt == kkk) && fl);
}
void pri(int k, int l){
    string s = "";
    for(int i = 0;i < l;i++){
        s.push_back(((k >> i) & 1) + '0');
    }
    cout << s << '\n';
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> t;
    while(t--){
        cin >> n >> kkk;
        cin >> ss;
        int fl = 0;
        for(int l = ss.length();l <= 15;l++){
            for(int k = 0;k < (1 << l);k++){
                if(ch(k, l, ss, kkk)){
                    pri(k, l);
                    fl = 1;
                    break;
                }
            }
            if(fl) break;
        }
        if(fl == 0) cout << "Impossible\n";
    }
    return 0;
}
