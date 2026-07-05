#include<bits/stdc++.h>
using namespace std;
string e[131072] = {""};
int a[18] = {0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536};
void nb(){
	int k = 1;
    for(int i = 1; i <= 15; i++){
        for(int j = 0; j < a[i+1]; j++){
            int l = 1;
            for(int m = 1; m <= 15; m++){
                if(j >= a[m+1]){
                    l = m+1;
                }else{
                    break;
                }
            }
            for(int m = 1; m <= i-l; m++){
                e[k] += '0';
            }
            int o = j;
            while(1){
                e[k] += '0' + o / a[l];
                o = o % a[l];
                l--;
                if(l == 0){
                    break;
                }
            }
            k++;
        }
    }
}int kk(string s){
    int b = 0, th = s.length();
    for(int i = 0; i < th; i++){
        b += (s[i] - '0') * a[th-i];
    }
    return b;
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    if(c <= 3){
        nb();
        while(t--){
            int n, k;
            string s;
            cin >> n >> k >> s;
            int b = kk(s), num = 0;
            while(1){
                num++;
                if(kk(e[num]) < b){
                    continue;
                }
                int eth = e[num].length();
                bool sum = 0;
                for(int i = 0; i < eth-n; i++){
                    bool p = 1;
                    for(int j = 0; j < n; j++){
                        if(e[num][i+j] != s[j]){
                            p = 0;
                            break;
                        }
                    }
                    if(p){
                        sum = 1;
                        break;
                    }
                }
                if(sum){
                    int ans = 0;
                    for(int i = 0; i < eth; i++){
                        for(int j = i; j < eth; j++){
                            string l = {""};
                            for(int x = i; x <= j; x++){
                                l += e[num][x];
                            }
                            if(kk(l) < b){
                                ans++;
                            }
                        }
                    }
                    if(ans == k){
                        cout << e[num] << endl;
                        break;
                    }
                }
                if(num ==131071){
                    cout << "Impossible";
                    break;
                }
            }
        }
    }else{
        while(t--){
            cout << "Impossible" << endl;
        }
    }
}
