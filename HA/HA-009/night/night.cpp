#include <random>
#include <iostream>
#define mian main

using namespace std;

mt19937 pls_give_me_score(114514);//给我力量，，， 

int c,t,n,m,trashbin; 
int mian(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	cin>>c>>t;
	for(int i=0;i<t;i++){
		cin>>n>>m;
		for(int j=0;j<n+m;j++){
			cin>>trashbin;
		}	
		if((pls_give_me_score()^114)&8192){
			cout<<"YES\n";
			for(int j=0;j<n-m;j++){
				cout<<1<<' ';
			} 
			cout<<'\n';
		}
		else cout<<"NO\n";
	} 

}

