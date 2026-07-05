#include<bits/stdc++.h>
using namespace std;
bool operator<(string a,string b){
	int k=min(a.size(),b.size());
	for(int i=0;i<k;i++){
		if(a[i]<b[i])return true;
		if(a[i]>b[i])return false;
	}
	if(b.size()>k)return true;
	return false;
}
map<string,int> K;
string now,toj;
vector<char> u;
vector<string> R;
int J(){
	K.clear();R.clear();
	for(int i=0;i<now.size();i++){
		string os="";
		for(int j=i;j<now.size();j++){
			os+=now[j];
			R.push_back(os);
		}
	}
	sort(R.begin(),R.end());
	for(int i=0;i<R.size();i++){
		if(K[R[i]])continue;
		K[R[i]]=i+1;
	}
	//cerr<<"J "<<K[toj]-1<<endl;
	return K[toj]-1;
}
bool dfs(int i,int to,int k){
	if(i==to){
		now="";
		for(int j=0;j<u.size();j++)now+=(u[j]+48);
		//cerr<<now<<" ";
		return (J()==k);
	}
	u.push_back(0);
	if(dfs(i+1,to,k))return 1;
	u.pop_back();
	u.push_back(1);
	if(dfs(i+1,to,k))return 1;
	u.pop_back();
	return 0;
}
void work3(){
	int n,k;
	string s;
	cin>>n>>k>>s;
	toj=s;
	int fl=0;
	for(int i=n;i<=15;i++)if(dfs(n,i,k)){
		cout<<now<<"\n";
		fl=1;
		break;
	}
	if(!fl)cout<<"Impossible\n";
	u.clear();
	cout<<flush;
	//cerr<<"DONE\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	if(c<=3){
		while(t--)work3();
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
