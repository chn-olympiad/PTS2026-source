//GZ-041 贵阳市第一中学 周代岳
#include<bits/stdc++.h>
using namespace std;
char s[30],ans[30];
int n,k,cd,c,t;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> t;
	while(t--){
        cin >> n >> k;
        cd = n;
        for(int i=0;i<n;i++){
            cin >> s[i];
            ans[i] = s[i];
        }
        for(int i=0;i<t){
            cout << 0;
        }
        for(int i=0;i<n;i++){
            cout << s[i];
        }
        cout << endl;
	}
	return 0;
}
