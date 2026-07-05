#include<bits/stdc++.h>
using namespace std;
const int U=15;
int len1,len, n, k, ca, T, cnt, hei;
string s,x,tmp,check1;
int check(string w){
//	cout << "check:"<<w<<endl;
	cnt = 0;
//	len=w.size();
	for(int i=0;i<len;i++){
		for(int j=1;i+j<=len;j++){
			check1=w.substr(i,j);
//			cout << "i ,j: "<<i<<" "<<j<<" " <<check1<<endl;
			if(check1<s){
				cnt++;
				if(cnt>k)return 2;
			} 
//			else{
//				cout << check1 << ">="<<endl;
//			}
		}
	}
//	cout << "cnt : " << cnt << endl;
	if(cnt==k){
		return 1;
	}
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> ca >> T;
	while(T--){
		cin >> n >> k;
		cin >> s;
		len=s.size();
		bool op=0;
		for(int i=0;i<len;i++){
			if(s[i]=='1'){
				op=1;
				break;
			}
		}
		if(op==0){
			puts("Impossible");
			continue;
		}
		if(ca<4){
			bool fl=0;
			queue<string> q;
			q.push(s);
			if(check(s)==1){
				cout << s << endl;
				continue;
			}
			while(!q.empty()){
				x=q.front();
				q.pop();
				len=x.size()+1;
				string tmp=x+'0';
				hei=check(tmp);
				if(hei<2){
					if(hei==1){
						fl=1;
						cout <<tmp << endl;
						break;
					}
					else if(len<U){
						q.push(tmp);
					}
				}
				tmp=x+'1';
				hei=check(tmp);
				if(hei<2){
					if(hei==1){
						fl=1;
						cout <<tmp << endl;
						break;
					}
					else if(len<U){
						q.push(tmp);
					}
				}
				tmp='0'+x;
				hei=check(tmp);
				if(hei<2){
					if(hei==1){
						fl=1;
						cout <<tmp << endl;
						break;
					}
					else if(len<U){
						q.push(tmp);
					}
				}
				tmp='1'+x;
				hei=check(tmp);
				if(hei<2){
					if(hei==1){
						fl=1;
						cout <<tmp << endl;
						break;
					}
					else if(len<U){
						q.push(tmp);
					}
				}
			}
			if(fl==0){
				puts("Impossible");
			}
		}
	}
}

