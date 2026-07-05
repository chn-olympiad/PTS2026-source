#include<bits/stdc++.h>
using namespace std;
int n,k,sd;
bool dui(string h,string s){
	int aa=0;
	for(int i=1;i<=h.length();i++){
		for(int j=1;j<=h.length()-i;j++){

		}
	}
	if(aa==k)
	return true;
	else
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	for(int qw=1;qw<=t;qw++){
		cin>>n>>k;
		string s;
		cin>>s;
		int nn=2;
		while(nn*(nn+1)/2<k)
		nn++;
		string ls;
		for(int i=0;i<nn;i++){
		ls+='0';
		}
		bool im=false;
		while(!dui(ls,s)){
			int uu=0,lk=0;
			//cout<<ls[uu]<<' '<<(!(ls[uu]=='0'))<<endl;
			while(!(ls[uu]=='0')){
				ls[uu]='0';
				uu++;
				if(uu>n){
				ls+='0';
				n++;
    			lk=1;
    			break;
				}
			}
   			if(lk==0)
   			ls[uu]='1';
			if(uu>=8){
			im=true;
			break;
			}
		}
		if(!im)
		cout<<ls<<endl;
		else
		cout<<"Impossible"<<endl;
	}
}
