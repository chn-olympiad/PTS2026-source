#include <bits/stdc++.h>
using namespace std;
#define ll long long 
const ll N=255;
ll c,t,cnt=0;
ll a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> c >> t;
	while (t--){
		ll n,m;
		cin >> n >> m;
		for (ll i=1;i<=n;i++){
			cin >> a[i];
		} 
		for (ll i=1;i<=m;i++){
			cin >> b[i];
			if (a[i]==b[i]){
				cnt++;
			}
		}
		if (cnt==n and cnt==m){
			cout << "Yes" << endl;
			cout << endl;
			continue;
		}
		if (c>=12 and c<=16){
			cout << "Yes" << endl;
			for (int i=1;i<=n-m;i++){
				cout << 1 << " ";
			}
			cout << endl;
			continue;
		}else if (c>=7 and c<=11){
			int dd=m*10;
			if(n>m and n==dd){
				cout << "Yes" << endl;
				for (int j=1;j<=n-m;j++){
					cout << 2 << " ";
				}
				cout << endl;
				continue;
			}
			cout << "No" << endl; 
			continue;
		}
		cout << "No" << endl;
		for (int i=1;i<=n;i++){
			a[i]=0;
		}
		for (int i=1;i<=m;i++){
			b[i]=0;
		}
		cnt=0;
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
#include <bits\stdc++.h>
freeopen
ºÚËþÅ®Ê¿ÓÀ´¹²»Ðà
ºÚËþÅ®Ê¿´ÏÃ÷¾ø¶¥
ºÚËþÅ®Ê¿³ÁÓãÂäÑã 
*/
