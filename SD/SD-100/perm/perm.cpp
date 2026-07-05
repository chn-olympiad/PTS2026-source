#include<bits/stdc++.h>
#include<perm.h>
using namespace std;

#define rd read()

inline int read(){
	int num=0,sign=1;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-') sign=-1; ch=getchar();}
	while(isdigit(ch)) num=(num<<1)+(num<<3)+ch-'0',ch=getchar();
	return num*sign;
}

const int N=3e4+10;

void init(int c,int t){
	return ;
}

int pre_mex[N],n;

map <pair<int,int>,int> mp;


int Qry(int l,int r){
	l=max(0,l),r=min(r,n-1);
	if(mp.find({l,r})!=mp.end())
		return mp[{l,r}]; 
	return mp[{l,r}]=query(l,r);
}

int get_pos0(){
	pre_mex[n-1]=n;
	for(int i=n-2;i>=0;i--){
		pre_mex[i]=Qry(0,i);
		if(pre_mex[i]==0){
			for(int j=0;j<=i;j++)
				pre_mex[j]=0;		
			return i+1;
		}	
	}
	return 0; 
}

void push(int &now,int lim,vector <int> &S,vector <int> &ans){
	while(now<=lim&&S.size()!=0)
		ans[S.back()]=now-1,S.pop_back(),now++;
	return ;
} 


void upd(int x,int &now,vector <int> &ans){
	ans[x]=now-1,now++;
}

vector <int> perm(int _){
	n=_;
	mp.clear();
	vector <int> ans(n,-1);
	for(int i=0;i<n;i++)
		pre_mex[i]=-1;
	int pos0=get_pos0();
	
	vector <int> S;
	S.clear();
	
	int now=1,x=pos0;
	
	while(pre_mex[x]==now&&x<n){
		upd(x,now,ans);
		while(pre_mex[x+1]==now&&x<n-1)
			x++,S.push_back(x);
		now++,x++;
	}	
	
	
	if(now==n+1){
		return ans;
	}
	
	if(x<n) upd(x,now,ans);
		
	int l=pos0-1,r=x+1;
	mp[{pos0,pos0}]=1; 
	
	int lim=pre_mex[x];

	if(l>=0){
		int val=Qry(l+1,r-1);
		push(now,val,S,ans);
		if(val!=lim){
			while(l>=0&&Qry(l,r-1)==val)
				S.push_back(l),l--;
		}
	} 
	
	
	while(1){
		while(l>=0){
			
			int val=Qry(l,r-1);
			
			upd(l,now,ans);
			
			push(now,val,S,ans);

			if(val==lim) break;
			
			while(l>0&&Qry(l-1,r-1)==val)
				l--,S.push_back(l);
			l--;
		}
		
		
		while(r<n){
			if(r==x+1){
				while(r<n&&Qry(0,r)==Qry(0,x))
					S.push_back(r),r++;
				continue;
			}
			int val=Qry(0,r);
			upd(r,now,ans);
			push(now,val,S,ans);
			if(val>lim){
				lim=val;
				r++;
				break; 
			}
			while(r<n&&Qry(0,r+1)==val)
				r++,S.push_back(r);
			r++;
		}

		if(now==n+1) break;
	}
	
	push(now,n,S,ans);

	return ans;
}

