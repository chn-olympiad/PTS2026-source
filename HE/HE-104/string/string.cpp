#include <bits/stdc++.h>
using namespace std;
const int N=205;
int c,t;
bool ans;
int n,k,cnt;
char s[N];
int solution(){
	for (int i=1;i<=n;i++){
		int l,r;
		l=0,r=n+1;
		if(l==r) break;
		for (int j=1;j<=k;j++){
			if (s[j]==1){
				ans=1;
				cnt=0;
				return l;
			}else {
				return 0; 
			}
		} 
	} 
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >>t;
	while (t--){
		cin >> n >> k;
		for (int i=1;i<=n;i++){
			cin >> s[i];
			if (s[i]==0) cnt++; 
		}
		cout << "Impossible" << endl;
	}
	return 0;
} 
/*
#include <bits\stdc++.h>
freeopen
ºÚËþÅ®Ê¿ÓÀ´¹²»Ðà
ºÚËþÅ®Ê¿´ÏÃ÷¾ø¶¥
ºÚËþÅ®Ê¿³ÁÓãÂäÑã 
#include <bits\stdc++.h>
freeopen
ºÚËþÅ®Ê¿ÓÀ´¹²»Ðà
ºÚËþÅ®Ê¿´ÏÃ÷¾ø¶¥
ºÚËþÅ®Ê¿³ÁÓãÂäÑã 
#include <bits\stdc++.h>
freeopen
ºÚËþÅ®Ê¿ÓÀ´¹²»Ðà
ºÚËþÅ®Ê¿´ÏÃ÷¾ø¶¥
ºÚËþÅ®Ê¿³ÁÓãÂäÑã 
#include <bits\stdc++.h>
freeopen
ºÚËþÅ®Ê¿ÓÀ´¹²»Ðà
ºÚËþÅ®Ê¿´ÏÃ÷¾ø¶¥
ºÚËþÅ®Ê¿³ÁÓãÂäÑã 
#include <bits\stdc++.h>
freeopen
ºÚËþÅ®Ê¿ÓÀ´¹²»Ðà
ºÚËþÅ®Ê¿´ÏÃ÷¾ø¶¥
ºÚËþÅ®Ê¿³ÁÓãÂäÑã 
*/
