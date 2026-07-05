#include<bits/stdc++.h>
using namespace std;
int k;
int n;
int ans=-1;
string sans;
string S;
void work(string s,string hs,int len,int cnt,int numA,int houzhuiB){
	int i;
	int thzB;
	//cout<<"s:"<<s<<"   hs:"<<hs<<"   len:"<<len<<"   cnt="<<cnt<<endl;
	string nws;
	if(cnt==k){
		if(ans==-1||ans>len){
			ans=len;
			sans=s;
		}
		return;
	}
	if((cnt>k)||(cnt>ans&&ans!=-1))return;
	//front
	//add0
	int addcnt=0;
	string ts=s;
	ts="0"+s;
	int j;
	bool f=0;
	for(i=1,j=0;i+j<len+1&&j<n-1;j++){
		if(S[j]==ts[i+j]){
			addcnt++;
		}
		else if(S[j]=='0'&&ts[i+j]=='1'){
			nws="A"+hs;
			work(ts,nws,len+1,cnt+len+1,numA+1,houzhuiB);
			break;
		}
		else{
			nws="C"+hs;
			work(ts,nws,len+1,cnt+addcnt,numA,houzhuiB);
			f=1;
			break;
		}
	}
		if(i+j==len+1&&f==0){
			nws="C"+hs;
			work(ts,nws,len+1,cnt+addcnt,numA,houzhuiB);
		}
	//add1
	addcnt=0;
	ts="1"+s;
	f=0;
	for(i=1,j=0;i+j<len+1&&j<n-1;j++){
		if(S[j]==ts[i+j]){
			addcnt++;
		}
		else if(S[j]=='0'&&ts[i+j]=='1'){
			nws="A"+hs;
			work(ts,nws,len+1,cnt+len+1,numA+1,houzhuiB);
			break;
		}
		else{
			nws="C"+hs;
			work(ts,nws,len+1,cnt+addcnt,numA,houzhuiB);
			f=1;
			break;
		}
	}
		if(i+j==len+1&&f==0){
			nws="C"+hs;
			work(ts,nws,len+1,cnt+addcnt,numA,houzhuiB);
		}
	
	
	//back
	
	//add0
	addcnt=0;
	ts=s+"0";
	nws=hs+"B";
	f=0;
	for(i=len-houzhuiB,j=0;i+j<len+1&&j<n-1;j++){
		if(S[j]==ts[i+j]){
			addcnt++;
		}
		else if(S[j]=='0'&&ts[i+j]=='1'){
			addcnt=0;
			nws[i]='A';
			numA++;
			f=1;
			break;
		}
		else{
			nws[i]='C';
			f=1;
			
			break;
		}
	}
		if(f==0){
			if(j==n-1)nws[i]='C';
			else{
				nws[i]='B';
				cnt++;
			}
		}
	thzB=0;
	for(j=len+1;j--;)if(nws[j]=='B')thzB++;
	else break;
	work(ts,nws,len+1,cnt+numA,numA,thzB);
	
	//add1
	
	addcnt=0;
	ts=s+"1";
	nws=hs+"B";
	f=0;
	for(i=len-houzhuiB,j=0;i+j<len+1&&j<n-1;j++){
		if(S[j]==ts[i+j]){
			addcnt++;
		}
		else if(S[j]=='0'&&ts[i+j]=='1'){
			addcnt=0;
			nws[i]='A';
			numA++;
			f=1;
			break;
		}
		else{
			nws[i]='C';
			f=1;
			
			break;
		}
	}
		if(f==0){
			if(j==n-1)nws[i]='C';
			else{
				nws[i]='B';
				cnt++;
			}
		}
	thzB=0;
	for(j=len+1;j--;)if(nws[j]=='B')thzB++;
	else break;
	work(ts,nws,len+1,cnt+numA,numA,thzB);
	
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	int houzhuiB=0;
	cin>>c>>t;
	int i,j;
	bool f=1;
	string s,hs;
	for(i=1;i<=t;i++){
		int numA=0,cnt=0;
		ans=-1;
		cin>>n>>k;
		cin>>s;
		S=s;
		for(j=1;j<n;j++){
			if(s[j-1]!=s[j]){
				f=0;
				break;
			}
		}
		if(s[0]=='0'&&f==1){
			hs[0]='C';
			for(j=1;j<n;j++)hs[j]='B';
			cnt=(n+2)*(n-1)/2;
			numA=0;
		}
		else if(s[0]=='1'&&f==1){
			hs[0]='C';
			for(j=1;j<n;j++)hs[j]='B';
			cnt=(n+2)*(n-1)/2;
			numA=0;
		}
		else if(s[0]=='0'&&f==0){
			int cnt=0,numA=0;
			int ii;
			for(j=0;j<n;j++){
				if(s[j]=='0'){
					hs[j]='A';
					numA++;
				}
				else break;
			}
			bool f=1;
			int mcnt=0;
			for(ii=n-1;ii>=j;ii--){
				if(s[ii]=='0'){
					mcnt++;
					if(mcnt>j)hs[ii]='A',numA++;
					else if(f) hs[ii]='B';
					else hs[ii]='C';
				}
				else{
					hs[ii]='C';
					mcnt=0;
					f=0;
				}
			}
			for(j=0;j<n;j++){
				if(hs[j]=='A'||hs[j]=='B')cnt+=n-j;
				if(hs[j]=='C'){
					for(ii=0;j+ii<n;ii++){
						if(s[ii]==s[j+ii])cnt++;
						else break;
					}
				}
			}
			//workA(s,hs,n,cnt,numA);
		}
	//	else if(s[0]=='1'&&f==0)workD(s,hs,n,0,numA);
	
		work(s,hs,n,cnt,numA,houzhuiB);
		if(ans!=-1)cout<<sans<<endl;
		else printf("Impossible\n");
	}
    return 0;
}
