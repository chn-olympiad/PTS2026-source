//GZ-011 毕节七星关东辰实验学校 洪崇昊 
#include<bits/stdc++.h>
#include<iostream>
#include<cstring>
using namespace std;
const int N=3e3;
int T;
int main(){
	freopen("string.in","r","stdin");
	freopen("string.out","w","stdout");
	cin>>T;
	while(T--){
		int n,k,nextbe[N],loca[N],num=0,sum=0;
		cin>>n>>k;
		bool flag=0;
		string s;
		cin>>s;
		for(int i=0;i<n;i++){
			if(s[i]-'0'){
				if(!flag) 
					loca[++num]=i;
				else 
					nextbe[++num]=i-loca[num-1]-1;
				flag=1;
				loca[num]=i;
			}
		}
		if(!flag){
			cout<<"Impossible"<<endl;
			continue;
		}
		int len=n,head=s[0]-'0';
		int last=0;
		if(head) last++; 
		sum+=n-1;
		for(int i=1;i<n;i++){
			if(s[i]-'0'){
				last++;
				if(head){
					if(last+1<=num){
						if(nextbe[last+1]>nextbe[2]) sum+=n-i;
						if(nextbe[last+1]<nextbe[2]) sum+=nextbe[last+1]+1;
						if(nextbe[last+1]==nextbe[2]&&last+1<=num){
							int j=last+1;
							while(nextbe[j+1]==nextbe[2]&&j+1<=num)
								j++;
							sum+=(j-last)*(nextbe[2]+1)+1+nextbe[j+1];
						}
					}
					else{
						sum+=n-i;
					}
				}	
			}
			else{
				if(head){
					sum+=n-i;
				}
				else{
					if(last+1<=num){
						if(nextbe[last+1]-(i-loca[last])+1>loca[1]) sum+=n-i;
						if(nextbe[last+1]-(i-loca[last])+1<loca[1]) sum+=nextbe[last+1]-(i-loca[last])+1;
						if(nextbe[last+1]-(i-loca[last])+1==loca[1]&&last+1<=num){
							int j=last+1;
							while(nextbe[j+1]==loca[1]&&j+1<=num)
								j++;
							sum+=(j-last)*(loca[1]+1)+nextbe[j+1];
						}
					}
					else{
						sum+=n-i;
					}
				}
			}
		}
		int rest=k-sum;
		if(rest<0){
			cout<<"Impossible"<<endl;
			continue;
		}
		if(rest==0){
			cout<<s<<endl;
			continue;
		}
		if(n>1)
			while(rest>=len+1){
				rest-=len+1;
				len++;
				s='0'+s;
				if(rest<0){
					cout<<"Impossible"<<endl;
					break;
				}
			}
		else{
			s='0'+s;
			len++;
			rest--;
			while(rest>=len+1){
				rest-=len+1;
				len++;
				s='0'+s;
			}
		}
		cout<<s<<endl;
	}
	return 0;
}
