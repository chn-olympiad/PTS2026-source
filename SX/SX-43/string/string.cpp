#include <iostream>
#include <algorithm>
using namespace std;
int c,t,n,k,nowl;
string ans="",s;
string towd(int x) {
	string s="";
	while(x) { s+=(char)((x&1)+48); x>>=1; }
	int p=s.size();
	for(int i=1;i<=max(nowl-p,0);i++) s+='0';
	reverse(s.begin(),s.end());
	return s;
}
void dfs(int l,int st) {
	if(ans!="") return;
	if(l==nowl) {
        string str=towd(st); int kp=0,f=0;
        for(int i=0;i<=nowl-1;i++) {
        	for(int j=i;j<=nowl-1;j++) {
        		string sr=str.substr(i,j-i+1);
                if(sr<s) kp++;
                if(sr==s) f=1;
			}
		}
		if(kp==k&&f) ans=str;
		return;
	}
	dfs(l+1,(st<<1));
	dfs(l+1,(st<<1)+1);
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--) {
    	cin>>n>>k>>s; ans="";
    	if(c>=0&&c<=3) {
    		for(int m=n;m<=15;m++) {
    			nowl=m;
                dfs(0,0);
                if(ans!="") {
                	cout<<ans<<'\n';
                	break;
				}
			}
			if(ans=="") cout<<"Impossible\n";
		} else if(c>=4&&c<=6) {
		    if(k==(n-1)*(n+2)/2) cout<<s<<'\n';
		    else if(k<(n-1)*(n+2)/2) cout<<"Impossible\n";
		    else {
		    	int p=k-(n-1)*(n+2)/2,q=s.size(),res=0,mm=1e9;
		    	while(p-(q-1)>=0) s+='0',p-=q-1;
                if(p==0) cout<<s<<'\n';
                else {
                	while(p>0) {
                		for(int i=q;i>=1;i--) {
                        	int r=i*(i+1)/2;
                        	if(p-r>=0) {
                        		s+='1'; p-=r;
                        		for(int j=1;j<=i;j++) s+='0';
                        		break;
							}
						}
					}
					if(p!=0) cout<<"Impossible\n";
					else cout<<s<<'\n';
				}
			}
		} else {
            for(int m=n;m<=500;m++) {
    			nowl=m;
                dfs(0,0);
                if(ans!="") {
                	cout<<ans<<'\n';
                	break;
				}
			}
			if(ans=="") cout<<"Impossible\n";
		}
    }
	return 0;
}