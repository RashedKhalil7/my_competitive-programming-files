#include <bits/stdc++.h>

using namespace std;

class TrieNode{
	public:
	TrieNode* child[2];
	TrieNode(){
		child[0] = child[1] = nullptr;
	}
};

class Trie{
	public:
	TrieNode* root;
	
	Trie(){
		root = new TrieNode();
	}
	
	void insert(int num){
		TrieNode* node = root;
		
		for(int i = 30 ;i>=0 ;i--){
			int T = (num >> i) & 1;
			if(!node->child[T]){
				node->child[T] = new TrieNode();
			}
			node = node->child[T];
		}
	}
	
	// Find Max xor value of two pair numbers
	
	int MaxXor(int num){
		TrieNode* node = root;
		int max_xor = 0;
		
		for(int i =30 ;i>=0 ;i--){
			int bit = (num >> i) & 1;
			int oppositeBit = 1 - bit;
			if(node->child[oppositeBit]){
				max_xor|=(1 << i);
				node = node->child[oppositeBit];
			}
			else{
				node = node->child[bit];
			}
		}
		return max_xor;
	}
	
};

int get_max_xor(vector<int>& a)
{
	Trie trie;
	
	int Max_Xor_ans = 0;
	
	trie.insert(a[0]);
	
	int n = a.size();
	for(int i =1 ;i<n ;i++){
		Max_Xor_ans = max(Max_Xor_ans , trie.MaxXor(a[i]));
		trie.insert(a[i]);
	}
	
	return Max_Xor_ans;		
}

void solve(){
	int n ;cin >> n;
	vector<int> a(n);
	for(int i =0;i <n ;i++)cin >> a[i];
	
	cout << get_max_xor(a);
}

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	// cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}