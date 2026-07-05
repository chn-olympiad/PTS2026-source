#include <bits/stdc++.h>
using namespace std;
#define I return
#define love 0
#define Sasuke ;
#define forever ;
#define ios cin.tie(0),cout.tie(0);
string s;
int n,k,c,t;
bool compair(string a,string b) {
	  for(int i = 0; i < min(a.size(),b.size());i++) 
	    if(a[i] != b[i]) return a[i] < b[i];
	  return a.size() < b.size();
}
bool check(string t) {
	int cnt = 0,f = 0;
     	for(int i= 1; i <= t.size(); i++) 
			for(int j = 0; j + i - 1 < t.size(); j++){ 
				string x;
				for(int kk = j; kk <= j + i - 1; kk++) x += t[kk];
				if(x == s) f = 1;
			    if(compair(x,s)) {
					cnt++;
                    }
			 
				}
				 

		return cnt == k && f;
}
int main() {
  freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
   ios
   cin >> c >> t;
  while(t--) {
	  cin >> n >> k;
	  cin >> s;
	  int f = 0;
	  for(int i = s.size(); i <= 15; i++)  {
		  if(f == 1) break;
	      for(int j = 0; j < (1 << i); j++)  {
			   string t;
	         for(int k = 0; k < i; k++) 
	            if((1 << k) & j) t += '1';
	            else t += '0';
	      
	           if(check(t)) {
				   cout << t << '\n';
				   f = 1;
				   break;
			   }
			}
		}
		if(f == 0) cout << "Impossible" << '\n';
  }
   I love Sasuke forever
}
