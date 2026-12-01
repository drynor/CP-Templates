vector<int> fail(string a) {
    int n = a.size(), ln = 0;
    vector<int> f(n, 0);
    for(int i = 1; i < n; i++){
        while(ln > 0 and a[ln] != a[i]) ln = f[ln-1];
        if(a[ln] == a[i]) ln++;
        f[i] = ln;
    }
    return f;
}
void kmp(string a, string b, vector<int> f){
    int n = a.size(), m = b.size(), ln = 0;
    for(int i = 0;i<n;i++){
        while(ln > 0 and b[ln] != a[i]) ln = f[ln-1];
        if(b[ln] == a[i]) ln++;
        if(ln == m){
            cout << i - ln + 1 << endl;
            ln = f[ln-1];
        }
    }
}
vector<vector<int>> automaton(string s){ // aut[s.length() + 1][26]
  s += '#';
  int n = s.length();
  vector<int> pi = fail(s);
  vector<vector<int>> aut(n, vector<int>(26));
  for(int i = 0; i < n; i++){
      for(int j = 0; j < 26; j++){
          if (i > 0 && 'A' + j != s[i])
              aut[i][j] = aut[pi[i - 1]][j];
          else
              aut[i][j] = i + ('A' + j == s[i]);
      }
  }
  return aut;
}
