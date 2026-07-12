#pragma warning(disable : 4786) //mapを使う際に識別子が長すぎるという警告を出さない
#pragma warning(disable : 4715) //値を返さないコントロールパスを警告しない
#pragma warning(disable : 4101) //ローカル変数が使われない場合の警告を出さない

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <string>
#include <cstdio>
#include <iterator>

using namespace std;

//********************************************************************************************
// nがWeierstrass半群に入っていればtrueを, そうでないならfalseを返す
//********************************************************************************************
bool InLambda(int n)
{
	//整数 n が非負であり,かつ1でも2でも4でもないならそれはnongapである.
	return  ( (n >= 0) && (n != 1) && (n != 2) && (n != 4) );
}



//********************************************************************************************
// F_8(F_2を f(x)=x^3+x+1 の根aを使って拡大した体)
// b1 + b2 * a + b3 * a^2 (bi = 0 or 1) を　b1b2b3というビット列で表現している.
//********************************************************************************************
class F_8 {
public:

	int a;
	//コンストラクタ
	F_8() { a = 0; }
	F_8(int b) { a = b; }

	// 演算子をオーバーロードしてF_8上の加減乗除を定義
	F_8 operator+(F_8 b);
	F_8 operator-(F_8 b);
	F_8 operator*(F_8 b);
	F_8 operator/(F_8 b);


	// 比較演算子を定義 等しいならtrueを返す それ以外ならfalse
	int operator==(F_8 b);

	// 元が0ならtrueを,1ならfalseを返す
	bool IsZero();

	// 元を表示
	string show();
};

//********************************************************************************************
// F_8の + 演算子をオーバーロード
// F_8の元の和をビット演算(排他的論理和)で表現している.
//********************************************************************************************
F_8 F_8::operator +(F_8 b)
{
	return F_8(a ^ b.a);
}

//********************************************************************************************
// F_8の - 演算子をオーバーロード
//********************************************************************************************
F_8 F_8::operator -(F_8 b)
{
	return *this + b;
}

//********************************************************************************************
// F_8の * 演算子をオーバーロード
//********************************************************************************************
F_8 F_8::operator *(F_8 b)
{
	int i;
	int temp1, temp2;

	temp1 = a;
	temp2 = 0;

	// 積を計算
	for (i=0; i<3; i++) {
		if ((temp1%2) == 1) {
			temp2 = temp2 ^ (b.a << i);
		}
		temp1 = temp1 >> 1;
	}

	// 3乗より大きい巾を処理
	if ((temp2 >> 4) == 1) {
		temp2 = temp2 ^ 22; // 22 = 10110(2) つまりa^4 + a^2 + a を加えている
	}
	
	// 4乗より大きい巾を処理
	if ((temp2 >> 3) == 1) {
		temp2 = temp2 ^ 11; // 11 = 1011(2) つまり a^3 + a + 1 を加えている
	}
	
	return F_8(temp2);
}

//********************************************************************************************
// F_8の / 演算子をオーバーロード
// ビット列で表現された元を単なる整数としてみると
// mod 3 で逆元と等しくなるという事実を使っている。この性質は偶然発見された.
//********************************************************************************************
F_8 F_8::operator /(F_8 b)
{
	// 1 の場合
	if (b.a == 1) {
		return *this;
	}

	// b.a が4 以下の場合
	if (b.a <= 4) {
		return (*this * F_8(b.a+3));
	}

	// b.a が5 以上の場合
	return (*this * F_8(b.a-3));
}

//********************************************************************************************
// F_8の == 演算子をオーバーロード
// 元を比較して等しいならtrueを、等しくないならfalseを返す.
//********************************************************************************************
int F_8::operator ==(F_8 b)
{
	return (a == b.a);
}

//********************************************************************************************
// 元が0ならtrueを,1ならfalseを返す
//********************************************************************************************
bool F_8::IsZero()
{
	if (a == 0) {
		return true;
	}
	return false;
}

//********************************************************************************************
// 元を根aの多項式で表示
//********************************************************************************************
string F_8::show()
{
	int j;
	string temp_s;

	if (a == 0) {
		temp_s = "0";
		return temp_s;
	}
	
	j = 0;
	if ((a >> 2) == 1){
		temp_s += "a^2";
		j = 1;
	}
	if (((a >> 1) % 2) == 1){
		if (j == 1) {
			temp_s += "+";
		}
		temp_s += "a";
		j = 1;
	}
	if ((a % 2) == 1) {
		if (j == 1) {
			temp_s += "+";
		}
		temp_s += "1";
	}

	return temp_s;
}

//********************************************************************************************
// 2次元射影空間上の点を定義
//********************************************************************************************
class Point {
public:
	F_8 x;
	F_8 y;
	F_8 z;

	// コンストラクタ
	Point() { x = 0; y = 0; z = 0;}
	Point(F_8 a, F_8 b, F_8 c) {x = a; y = b; z = c;}
	Point(int a, int b, int c) {x = F_8(a); y = F_8(b); z = F_8(c);}

	// 演算子のオーバーロード
	int operator==(Point q);

	// 座標を表示
	string show();
};

//********************************************************************************************
// 点の == 演算子をオーバーロード
//二つのpointを比較して、等しいならtrueを、等しくないならfalseを返す.
//********************************************************************************************
int Point::operator ==(Point q) {
	return (x == q.x) && (y == q.y) && (z == q.z);
}

//********************************************************************************************
// 点の座標を表示
//********************************************************************************************
string Point::show()
{
	string temp_s;
	temp_s = "[" + x.show() + " : " + y.show() + " : " + z.show() + "]";
	return temp_s;
}

//********************************************************************************************
// 級数展開された多項式の項 a z_u を定義
//********************************************************************************************
class Term {
public:
	F_8 a;
	int u;

	// コンストラクタ
	Term(F_8 b, int v) {a = b; u = v;}
	Term(int b, int v) {a = b; u = v;}

	// 点pにおける値を返す
	F_8 function(Point p);

	//a z_uの形で表示
	string show();
};

//********************************************************************************************
// yの巾を計算する関数を定義
// とりあえず再帰で書いてます
// そのうち繰り返し二乗法で書き直したいが時間が...
//********************************************************************************************
F_8 y_power(F_8 a, int k)
{
	if (a.IsZero()) {
		return F_8(0);
	}
	if (k == 0) {
		return F_8(1);
	}
	if (k <= -1) {
		return (F_8(1) / a) * y_power(a, k+1);
	}
	// k >= 1
	return a * y_power(a, k-1);
}

//********************************************************************************************
// 点pにおける項の値を返す関数を定義
//********************************************************************************************
F_8 Term::function(Point p) {
	int lambda;
	int k;

	// u=0 の場合 z_uは定数関数
	if (u == 0) {
		return a;
	}
	// 点P_23=(1:0:0) すなわち無限遠点での項の値を定義
	if (p.z == 0) {
		return 0;
	}

	// u = lambda + 3*k を計算する. lambda の値は0,5,7のいずれか.
	// (C++ では負数の % が負になり得るため case -1,-2 も扱う)
	lambda = u % 3;
	k = (u - lambda) / 3;
	switch (lambda) {
	case 0:
		break;
	case 1:
		lambda = 7;
		k = k - 2;
		break;
	case 2:
		lambda = 5;
		k = k - 1;
		break; // 修正: 以前は break がなく case -2 に落ちていた
	case -2:
		// u ≡ 1 (mod 3) の負の代表 (例: u=-2 → 7+3*(-3))
		lambda = 7;
		k = k - 3;
		break;
	case -1:
		// u ≡ 2 (mod 3) の負の代表 (例: u=-1 → 5+3*(-2))
		lambda = 5;
		k = k - 2;
		break;
	}

	// z_u = z_{lambda} (z_3)^k なのでlambdaの値で処理を分岐
	switch (lambda) {
	case 0:
		return a * y_power(p.y, k);
	case 7:
		return a * p.x * p.x * p.y * y_power(p.y, k);
	case 5:
		return a * p.x * p.y * y_power(p.y, k);
	default:
		return F_8(0);
	}
}

//********************************************************************************************
// 項を級数の形で表示
//********************************************************************************************
string Term::show() {
	char buffer[10];
	string temp_s;

	sprintf(buffer,"%d", u);
	if (a.a == 1) {
		temp_s += "z_{"; temp_s += buffer; temp_s += "}";
		return temp_s;
	}
	if (a.a == 4 || a.a == 2) {
		temp_s = a.show() + " z_{" + buffer + "}";
		return temp_s;
	}

	return "(" + a.show() + ")" + " z_{" + buffer + "}";
}

//********************************************************************************************
// 級数展開された多項式を定義
//********************************************************************************************
class Polynomial {
public:
	// 多項式をtermのvectorで定義
	vector<Term> poly;

	// 点pにおける値を返す
	F_8 function(Point p);

	// + 演算子をオーバーロードして多項式の和を定義
	Polynomial operator+(Polynomial poly2);

	// * 演算子をオーバーロードしてF_8との積を定義
	Polynomial operator*(F_8 a);

	// * 演算子をオーバーロードしてTermとの積を定義
	Polynomial operator*(Term term);

	// R部を返す関数
	Polynomial R_part();

	// {z_u}の級数で表示
	string show();
};

//********************************************************************************************
// 点pにおける多項式の値を定義
//********************************************************************************************
F_8 Polynomial::function(Point p) {
	vector<Term>::iterator i;
	F_8 temp_a(0);

	// もしpolyに何も入っていなければ多項式は0である
	if (poly.size() == 0) {
		return F_8(0);
	}

	// 各項の値の和を計算する
	for (i = poly.begin(); i != poly.end(); i++) {
		temp_a = temp_a + (*i).function(p);
	}
	return temp_a;
}

//********************************************************************************************
// 多項式の + 演算子をオーバーロード
//********************************************************************************************
Polynomial Polynomial::operator +(Polynomial poly2)
{
	Polynomial temp_poly = *this;
	vector<Term>::iterator i,j;
	int flag = 0; // 重複する項が存在したかどうかのフラグ

	// もし+の左側のpolyに何も入っていないなら右側の多項式をそのまま返す
	if (poly.size() == 0) {
		return poly2;
	}

	for (i = poly2.poly.begin(); i != poly2.poly.end(); i++) {
		for (j = temp_poly.poly.begin(); j != temp_poly.poly.end(); j++) {
			// 付値が重複する項がないか調べる
			if ( (*j).u == (*i).u) {
				// あれば係数を足す
				(*j).a = (*j).a + (*i).a;
				// 係数の和が0なら取り除く
				if ((*j).a.IsZero()) {
					temp_poly.poly.erase(j);
				}
				flag = 1; // 重複する項があったのでフラグをonにする
				break;
			}
		}
		
		// 付値が重複する項が無ければ末尾に追加
		if (flag == 0) {
			temp_poly.poly.push_back(*i);
		}
		flag = 0; // フラグをoffにする
	}
	
	return temp_poly;
}

//********************************************************************************************
// 多項式の * 演算子をオーバーロードしてF_8との積を定義
//********************************************************************************************
Polynomial Polynomial::operator *(F_8 a)
{
	vector<Term>::iterator i;
	Polynomial temp_p;

	// もしaが0なら0を返す
	if (a.IsZero()) {
		return temp_p;
	}

	for (i = poly.begin(); i != poly.end(); i++) {
		temp_p.poly.push_back(Term((*i).a * a , (*i).u));
	}

	return temp_p;
}

//********************************************************************************************
// 多項式の * 演算子をオーバーロードして項と多項式の積を定義
//********************************************************************************************
Polynomial Polynomial::operator *(Term term)
{
	Polynomial temp_p1, temp_p2;
	vector<Term>::iterator i;
	int lambda1, lambda2;
	int k1, k2;

	// u2 = lambda2 + 3 * k2 を計算する. lambda の値は0,5,7のいずれか.
	lambda2 = term.u % 3;
	k2 = (term.u - lambda2)/3;
	switch (lambda2) {
	case 0:
		break;
	case 1:
		lambda2 = 7;
		k2 = k2 - 2;
		break;
	case 2:
		lambda2 = 5;
		k2 = k2 - 1;
		break;
	case -2:
		lambda2 = 7;
		k2 = k2 - 3;
		break;
	case -1:
		lambda2 = 5;
		k2 = k2 - 2;
		break;
	}

	for (i = poly.begin(); i != poly.end(); i++) {
		// temp_p2 を空にする
		temp_p2.poly.clear();

		// u1 = lambda1 + 3 * k1 を計算する. lambda の値は0,5,7のいずれか.
		lambda1 = (*i).u % 3;
		k1 = ((*i).u - lambda1)/3;
		switch (lambda1) {
		case 0:
			break;
		case 1:
			lambda1 = 7;
			k1 = k1 - 2;
			break;
		case 2:
			lambda1 = 5;
			k1 = k1 - 1;
			break;
		case -2:
			lambda1 = 7;
			k1 = k1 - 3;
			break;
		case -1:
			lambda1 = 5;
			k1 = k1 - 2;
			break;
		}

		// lambda1 と lambda2の値によって積の値を場合分けしている.
		if ( (lambda1==0) || (lambda2==0) ) {
			temp_p2.poly.push_back(Term(term.a * (*i).a , term.u + (*i).u));
			temp_p1 = temp_p1 + temp_p2;
		}
		else if( (lambda1==7) && (lambda2==7) ) {
			temp_p2.poly.push_back(Term(term.a * (*i).a , 5 + 3*(k1 + k2 + 3)));
			temp_p2.poly.push_back(Term(term.a * (*i).a , 7 + 3*(k1 + k2)));
			temp_p1 = temp_p1 + temp_p2;
		}
		else if ( (lambda1==5) && (lambda2==5) ) {
			temp_p2.poly.push_back(Term(term.a * (*i).a , 7 + 3*(k1 + k2 + 1)));
			temp_p1 = temp_p1 + temp_p2;
		}
		else {
			temp_p2.poly.push_back(Term(term.a * (*i).a , 3*(k1 + k2 + 4)));
			temp_p2.poly.push_back(Term(term.a * (*i).a , 5 + 3*(k1 + k2)));
			temp_p1 = temp_p1 + temp_p2;  
		}
	}
	
	return temp_p1;
}

//********************************************************************************************
// 多項式のR部(uがnon-gapである部分)を返す関数
//********************************************************************************************
Polynomial Polynomial::R_part()
{
	vector<Term>::iterator i;
	Polynomial temp_p;
	int flag = 0;

	temp_p = *this;

	//　uの値が負または1, 2, 4の場合の項を消す
	while (flag == 0) {
		flag = 1;
		for (i = temp_p.poly.begin(); i != temp_p.poly.end(); i++) {
			if (!InLambda((*i).u)) {
				temp_p.poly.erase(i);
				flag = 0;
				break;
			}
		}
	}

	return temp_p;
}

//********************************************************************************************
// Termに付値による順序をいれる
//********************************************************************************************
bool order_of_Term(Term a, Term b) {
   return a.u < b.u;
}

//********************************************************************************************
// 多項式を級数展開された形で表示
//********************************************************************************************
string Polynomial::show()
{
	int flag = 0; // 最初の項の文字列を格納したらonにする
	string temp_s;

	vector<Term>::iterator i;

	// もしpolyに何も入っていないなら"0"を返す
	if (poly.size() == 0) {
		temp_s += "0";
		return temp_s;
	}
	
	sort(poly.begin(), poly.end(), order_of_Term);
	// 表示する文字列を作る
	for (i = poly.begin(); i != poly.end(); i++ ) {
		if (flag == 0) {
			temp_s = (*i).show();
			flag = 1;
		}
		else {
			temp_s += " + " + (*i).show();
		}
  }

	return temp_s;
}

//********************************************************************************************
// 級数展開された微分の項 a zeta_vを定義
//********************************************************************************************
class D_Term {
public:
	F_8 a;
	int v;

	//コンストラクタ
	D_Term(F_8 b, int n) { a = b; v = n;}
	D_Term(int b, int n) { a = b; v = n;}

	//a zeta_vの形で表示
	string show();
};

//********************************************************************************************
// Termに付値による順序をいれる
//********************************************************************************************
bool order_of_DTerm(D_Term a, D_Term b) {
   return a.v < b.v;
}

//********************************************************************************************
// 微分の項を級数の形で表示
//********************************************************************************************
string D_Term::show()
{
	char buffer[10];
	sprintf(buffer,"%d", v);
	return  a.show() + " zeta_{" + buffer + "}";
}

//********************************************************************************************
// 微分を定義
//********************************************************************************************
class Differential {
public:
	vector<D_Term> diff;

	// + 演算子をオーバーロードして微分の和を定義
	Differential operator+(Differential diff2);

	// * 演算子をオーバーロードして多項式の項との積を定義
	Differential operator*(Term term);

	// * 演算子をオーバーロードしてF_8との積を定義
	Differential operator*(F_8 a);

	// p次の切断を返す関数
	Differential truncation(int p);

	//級数で表示
	string show();
};

//********************************************************************************************
// 微分の + 演算子をオーバーロード
//********************************************************************************************
Differential Differential::operator +(Differential diff2)
{
  Differential temp_diff = *this;
	vector<D_Term>::iterator i,j;
	int flag = 0; // 重複する項が存在したかどうかのフラグ

	// もし+の左側のdiffに何も入っていないなら右側の多項式をそのまま返す
	if (diff.size() == 0) {
		return diff2;     
	}

	for (i = diff2.diff.begin(); i != diff2.diff.end(); i++) {
		for (j = temp_diff.diff.begin(); j != temp_diff.diff.end(); j++) {
			// 付値が重複する項がないか調べる
			if ( (*j).v == (*i).v) {
				// あれば係数を足す
				(*j).a = (*j).a + (*i).a;
				// 係数の和が0なら取り除く
				if ((*j).a.IsZero()) {
					temp_diff.diff.erase(j);
				}
				// 重複する項があったのでフラグをonにする
				flag = 1;
				break;
			}
		}
		// 付値が重複する項が無ければ末尾に追加 
		if (flag == 0) {
			temp_diff.diff.push_back(*i);
		}

		// フラグをoffにする
		flag = 0;
	}

	return temp_diff;
}

//********************************************************************************************
// 微分の * 演算子をオーバーロードして多項式の項と微分の積を定義
//********************************************************************************************
Differential Differential::operator *(Term term)
{
	Differential temp_d1, temp_d2;
	vector<D_Term>::iterator i;
	int lambda1, lambda2;
	int l1, l2;

	// u = lambda1 + 3*l1 を計算する. lambda の値は0,5,7のいずれか.
	lambda1 = term.u % 3;
	l1 = (term.u - lambda1)/3;
	switch (lambda1) {
	case 0:
		break;
	case 1:
		lambda1 = 7;
		l1 = l1 - 2;
		break;
	case 2:
		lambda1 = 5;
		l1 = l1 - 1;
		break;
	case -2:
		lambda1 = 7;
		l1 = l1 - 3;
		break;
	case -1:
		// 修正: 以前は lambda2 = 5 と誤って書いていた
		lambda1 = 5;
		l1 = l1 - 2;
		break;
	}

	for (i = diff.begin(); i != diff.end(); i++) {
		// temp_d2 を空にする
		temp_d2.diff.clear();

		// v = lambda2+ 3*l2 を計算する. lambda2 の値は0,5,7のいずれか.
		lambda2 = (*i).v % 3;
		l2= ((*i).v - lambda2)/3;
		switch (lambda2) {
		case 0:
			break;
		case 1:
			lambda2 = 7;
			l2 = l2 - 2;
			break;
		case 2:
			lambda2 = 5;
			l2 = l2 - 1;
			break;
		case -2:
			lambda2 = 7;
			l2 = l2 - 3;
			break;
		case -1:
			lambda2 = 5;
			l2 = l2 - 2;
			break;
		}

		// lambda1 と lambda2の値によって積の値を場合分けしている.
		if (lambda1==0) {
			temp_d2.diff.push_back(D_Term(term.a * (*i).a , (*i).v - term.u));
			temp_d1 = temp_d1 + temp_d2;
		}
		else if(lambda1 == 5) {
			switch (lambda2) {
 			case 0:
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 7+3*(l2 - l1 - 4)));
				temp_d1 = temp_d1 + temp_d2;
				break;
			case 5:
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 3*(l2 - l1)));
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 7 + 3*(l2 - l1)));
				temp_d1 = temp_d1 + temp_d2;
				break;
			case 7:
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 5 + 3*(l2 - l1 -1)));
				temp_d1 = temp_d1 + temp_d2;
				break;
			}
		}
		else {
			switch (lambda2) {
			case 0:
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 5 + 3 * (l2 - l1 -4)));
				temp_d1 = temp_d1 + temp_d2;
				break;
			case 5:
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 5 + 3 * (l2 - l1)));
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 7 + 3 * (l2 - l1 - 3)));
				temp_d1 = temp_d1 + temp_d2;
				break;
			case 7:
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 3*(l2 - l1)));
				temp_d2.diff.push_back(D_Term(term.a * (*i).a, 7 + 3*(l2 - l1)));
				temp_d1 = temp_d1 + temp_d2;
				break;
			}
		}
	}

	return temp_d1;
}

//********************************************************************************************
// 微分の * 演算子をオーバーロードしてF_8との積を定義
//********************************************************************************************
Differential Differential::operator*(F_8 a)
{
	vector<D_Term>::iterator i;
	Differential temp_d;

	//もしaが0なら0を返す
	if (a.IsZero()) {
		return temp_d;
	}

	for (i = diff.begin(); i != diff.end(); i++) {
		temp_d.diff.push_back( D_Term((*i).a*a, (*i).v) );
	}
	return temp_d;
}

//********************************************************************************************
// 微分のp次の切断(vの値がgapかつp以下の部分)を返す関数
//********************************************************************************************
Differential Differential::truncation(int p)
{
	vector<D_Term>::iterator i;
	Differential temp_d;
	int flag = 0;

	temp_d = (*this);

	// vの値がpより大きいかまたはnongapである項を消す
	while (flag == 0) {
		flag = 1;	
		for (i = temp_d.diff.begin(); i != temp_d.diff.end(); i++) {
			if ( InLambda((*i).v) || (*i).v > p ) {
				temp_d.diff.erase(i);
				flag = 0;
				break;
			}
		}
	}

	return temp_d;
}

//********************************************************************************************
// 微分を級数で表示
//********************************************************************************************
string Differential::show()
{
	int flag = 0; // 最初の項の文字列を格納したらonにする
	string temp_s;

	vector<D_Term>::iterator i;

	// もしdiffに何も入っていないなら"0"を返す
	if (diff.size() == 0) {
		temp_s = "0";
		return temp_s;
	}

	sort(diff.begin(), diff.end(), order_of_DTerm);
	// 表示する文字列を作る	
	for (i = diff.begin(); i != diff.end(); i++) {
		if (flag == 0) {
			temp_s = (*i).show();
			flag = 1;
		}
		else {
			temp_s += " + " + (*i).show();
		}
	}
	return temp_s;
}

//********************************************************************************************
// Klein_quartic を定義
//********************************************************************************************
F_8 Klein_quartic(Point p)
{
  return (p.x*p.x*p.x*p.y + p.y*p.y*p.y + p.x);
}

//********************************************************************************************
// シンドロームを定義
//********************************************************************************************
F_8 Syndrome(vector<Point> P, vector<F_8> error, Polynomial f)
{

	F_8 temp(0);
	vector<Point>::iterator i;
	vector<F_8>::iterator j;

	j = error.begin();
	for(i = P.begin(); i != P.end(); i++) {
		temp = temp + ((*j) * f.function(*i));
		j++;
	}

	return temp;
}

//********************************************************************************************
// シンドロームをTermでも使えるようにオーバーロード
//********************************************************************************************
F_8 Syndrome(vector<Point> P, vector<F_8> error, Term t)
{

	F_8 temp(0);
	vector<Point>::iterator i;
	vector<F_8>::iterator j;

	j = error.begin();
	for (i = P.begin(); i != P.end(); i++) {
		temp = temp + (*j) * t.function(*i);
		j++;
	}

	return temp;
}

//********************************************************************************************
// min Aを返す関数
//********************************************************************************************
set<int> minA(set<int> A)
{
	int lambda;
	int a;
	int min_set;
	int flag;
	set<int> temp_set;
	set<int>::iterator itr_set;

	itr_set = A.begin();

	// 集合が空ならそのまま空集合を返す
	if (itr_set == A.end()) {
		return temp_set;
	}

	// 集合の最初の要素,つまり一番小さい要素は必ずmin Aに入る
	a = (*itr_set);
	temp_set.insert(a);
	min_set = a;
	itr_set++;

	for ( ;itr_set != A.end(); itr_set++) {
		lambda = 3;
		a = (*itr_set);
		flag = 0;
		while(a - lambda >= min_set) {
			if (A.count(a - lambda) == 1) {
				flag=1;
				break;
			}

			if (lambda == 3) {
				lambda = 5;
			}
			else {
				lambda++;
			}
		}
		if (flag == 0) {
			temp_set.insert(a);
		}
	}

	return temp_set;
}

//********************************************************************************************
// max Aを返す関数
//********************************************************************************************
set<int> maxA(set<int> A)
{
	int lambda;
	int a;
	int flag;
	int max_set;
	set<int> temp_set;
	set<int>::reverse_iterator ritr_set;

	ritr_set = A.rbegin();

	// 集合が空ならそのまま空集合を返す
	if (ritr_set == A.rend()) {
		return temp_set;
	}

	// 集合の最後の要素,つまり一番大きい要素は必ずmax Aに入る
	temp_set.insert(*ritr_set);
	a = (*ritr_set);
	max_set = a;
	ritr_set++;

	for ( ; ritr_set != A.rend(); ritr_set++) {
		a = (*ritr_set);
		lambda = 3;
		flag = 0;
		while(a + lambda <= max_set) {
			if (A.count(a + lambda) == 1) {
				flag=1;
				break;
			}

			if (lambda == 3) {
				lambda = 5;
			}
			else {
				lambda++;
			}
		}

		if (flag == 0) {
			temp_set.insert(a);
		}

	}

	return temp_set;
}

//********************************************************************************************
// F_8のベクトルを表示
//********************************************************************************************
string show_F_8_vector(vector<F_8> vec)
{
  int i=0;
  string temp_s;
  vector<F_8>::iterator itr_f8;

  temp_s = "( ";
  for (itr_f8 = vec.begin(); itr_f8 != vec.end(); itr_f8++) {
    if (i == 0) {
      temp_s += (*itr_f8).show();
      i=1;
      // 修正: 以前はここで itr_f8++ しており要素を1つ飛ばしていた
      continue;
    }
    temp_s += ", " + (*itr_f8).show();
  }
  temp_s += " )";

  return temp_s;
}

//********************************************************************************************
// set<int> の元を表示
//********************************************************************************************
string show_set_int(set<int> A)
{
	string temp_s;
	set<int>::iterator i;
	int flag = 0;
	char buffer[10];

	if (A.size() == 0) {
		temp_s = "\\emptyset";
		return temp_s;
	}

	for (i = A.begin(); i != A.end(); i++) {
		sprintf(buffer,"%d", (*i));
		if (flag == 0) {
			temp_s = "\\{ ";
			temp_s += buffer;
			flag=1;
		}
		else {
			temp_s += " , ";
			temp_s += buffer;
		}
	}
	temp_s += " \\}";

	return temp_s;
}

//********************************************************************************************
// sigma _m を生成するための準備として用意する集合Bを生成
//********************************************************************************************
set<int> generate_B(set<int> delta)
{
	int i;
	int c;
	int th; // 閾値
	int max_delta;
	int flag;
	set<int> temp_set_int;
	set<int>::iterator itr_int;
	
	// sigma _mを生成する準備
	//deltaの最大元に1を足し,それより大きくかつ5以上のnongapをもとめてそれを閾値とする	
	//ちなみにdeltaの最大元はBに入らない
	if (delta.size() == 0) {
		max_delta = 0;
	}
	else {
		max_delta = *max_element(delta.begin(), delta.end());
	}
	th = max_delta + 1;
	while (1) {
		if (InLambda(th)) {
			break;
		}
		th++;
	}

	//deltaの最大元未満の数について判定して無限集合を集合Bと閾値thに分割する
	for (i=0; i<max_delta; i++) {
		flag = 1;
		if (InLambda(i)) {
			flag = 0;
			for (itr_int = delta.begin(); itr_int != delta.end(); itr_int++) {
				c = (*itr_int);
				// c - i \in \Lambda ならフラグを1にする
				if (InLambda(c - i)) {
					flag = 1;
					break;
				}
			}
			// フラグが0のまま つまり\forall c \in \delta _m , c - i \notin \Lambda ならiを集合に含める
			if(flag == 0) {
				temp_set_int.insert(i);
			}
		}
	}
	// min A を求める場合にはAの中の小さい値のみを考えれば十分であろうと思われる
	// そのため,閾値以上のnongapをBに50個ほど追加する
	for (i=th; i<th+50; i++) {
		if (InLambda(i)){
			temp_set_int.insert(i);
		}
	}

	return temp_set_int;
}

//********************************************************************************************
// 写像F_m または G_mを表示
//********************************************************************************************

//********************************************************************************************
// メイン関数
//********************************************************************************************
int main()
{
	//==========================================================================================
	// Data structures
	//==========================================================================================
	int m; // 反復に用いる変数 実際は-1 \leq m \leq M だが内部的に 0 \leq m \leq M+1と表現
	int M = 20; // 反復の上限 (重み2程度まで十分)
	vector< Point > P; // 符号に使う23個の有理点の集合
	vector< F_8 > error; // エラーベクトル
	map<int, set<int> > sigma; // \sigma \subset \Lambda
	map<int, set<int> > delta; // \sigma \subset \Lambda
	map<int, map<int , Polynomial> > F; // F_m : \sigma _m \rightarrow R
	map<int, map<int , Polynomial> >	G; // G_m : \delta _m \rightarrow R
	map<int, map<int , Differential> > phi; // \phi : \sigma _m \rightarrow \Omega (-\infty Q)
	map<int, map<int , Differential> > psi; // \psi : \delta _m \rightarrow \Omega (-\infty Q)

	//==========================================================================================
	// Temporary structures
	//==========================================================================================
	map< int , F_8 > alpha;
	set< int > delta_prime;

	//---------------------------------------------------------------------------------- 
	// その他の変数
	//---------------------------------------------------------------------------------- 
	// 論文中で用いられている記号(若干の修正を加えてあるが)
	int s, t, a, b, c;
	Polynomial f_tilde, f, g;
	Differential phi2, psi2;

	// 内部的に使われる変数
	int i,j,k;
	int flag; //フラグ
	Polynomial temp_poly;
	Differential temp_diff;
	Point temp_point;
	set<int> temp_set_int;
	map<int, Polynomial> temp_map_poly;
	map<int, Differential> temp_map_diff;
	vector<Point>::iterator itr_point;
	set<int>::iterator itr_int, itr_int2;
	ofstream fout("result.tex");

	//ファイルが開かれたかどうかチェック
	if (!fout) {
		cout << "Cannot open output file.\n";
		return 1;
	}

	// 表示
	fout << "\\documentclass[11pt, a4j,fleqn]{jarticle}" << endl;
	fout << "\\usepackage{amsmath, amsfonts, amssymb}" << endl;
	fout << "\\begin{document}" << endl;
	
	//---------------------------------------------------------------------------------- 
	// Klein quartic の有理点23個を生成してPに格納
	//---------------------------------------------------------------------------------- 
	for (i=1;i<8;i++) {
	  for (j=0;j<8;j++) {
	    temp_point = Point(i, j, 1);
	    if (Klein_quartic(temp_point).IsZero()) {
	      P.push_back(temp_point);
	    }
	  }
	}
	P.push_back(Point(1, 0, 0));
	P.push_back(Point(0, 0, 1));

	//---------------------------------------------------------------------------------- 
	// 格納した有理点を表示
	//---------------------------------------------------------------------------------- 
	fout << "Rational points on Klein quartic on $\\mathbb{F}_8$" << endl;
	fout << "\\begin{align*}" << endl;
	i= 0;
	for (itr_point = P.begin(); itr_point != P.end(); itr_point++) {
		fout << "P_{" << i+1 << "} & = " << (*itr_point).show() << "\\\\" << endl;
		i++;
	}
	fout << "\\end{align*}" << endl;

	//---------------------------------------------------------------------------------- 
	// エラーベクトルの値を定義
	//---------------------------------------------------------------------------------- 
	for (i=0;i<23;i++) {
		if (i==0) {
			error.push_back(F_8(1));
		}
		else {
			error.push_back(F_8(0));
		}
	}

	//---------------------------------------------------------------------------------- 
	// エラーベクトルの値を表示
	//---------------------------------------------------------------------------------- 
	fout << "Error vector which we use" << endl;
	fout << "\\[" << endl;
	fout << " e = " << show_F_8_vector(error) << endl;
	fout << "\\]" << endl;

	//==========================================================================================
	//Initialization
	//==========================================================================================

	sigma.insert(make_pair(-1, temp_set_int));
	sigma[-1].insert(0);

	F.insert(make_pair(-1, temp_map_poly));
	temp_poly.poly.push_back(Term(F_8(1), 0));
	F[-1].insert(make_pair(0, temp_poly));
	temp_poly.poly.clear();

	phi.insert(make_pair(-1, temp_map_diff));
	phi[-1].insert(make_pair(0, temp_diff));

	delta.insert(make_pair(-1, temp_set_int));

	// 便宜上Gとpsiに値を入れていたが、mapを使うのでいらなくなった
	//G.push_back(temp_map_poly);	
	//psi.push_back(temp_map_diff);
	
	//---------------------------------------------------------------------------------- 
	// 表示
	//---------------------------------------------------------------------------------- 
	fout << "Initialization" << endl;
	fout << "\\begin{align*}" << endl;
	fout << "\\sigma_{-1} &= " << show_set_int(sigma[-1]) << "\\\\" <<endl;
	fout << "F_{-1}(0) &= " << F[-1][0].show() << "\\\\" << endl;
	fout << "\\phi _{-1}(0) &= " << phi[-1][0].show() << "\\\\" << endl;
	fout << "\\delta_{-1} &= " << show_set_int(delta[-1]) <<endl;
	fout << "\\end{align*}" << endl;

	//==========================================================================================
	// 反復
	//==========================================================================================
	for (m=0; m<=M; m++) {

		//---------------------------------------------------------------------------------- 
		// 表示の準備と変数の初期化
		//---------------------------------------------------------------------------------- 
		fout << "=====================================\\\\" << endl;
		fout << "$m = " << m << "$ \\\\" << endl;
		alpha.clear();
		delta_prime.clear();

		//==========================================================================================
		// step 1.
		//==========================================================================================

		//---------------------------------------------------------------------------------- 
		// 表示の準備
		//---------------------------------------------------------------------------------- 
		fout << "------------------------------------- \\\\" << endl;
		fout << "step 1.\\\\" << endl;
		fout << "$ \\sigma_{" << m-1 << "} = " << show_set_int(sigma[m-1]) << "$ \\\\" << endl;

		// alpha を生成
		for (itr_int = sigma[m-1].begin(); itr_int != sigma[m-1].end(); itr_int++) {
			s = (*itr_int);
			f_tilde = (F[m-1][s] * Term(1, m-s)).R_part();
			alpha.insert(make_pair(s, Syndrome(P, error, f_tilde)));

			//---------------------------------------------------------------------------------- 
			// 生成されたalpha(s)の値ごとに表示
			//----------------------------------------------------------------------------------
			fout << "$ s = " << s << "$ \\\\" << endl;
			fout << "$ \\tilde{f}$ = R-part of $F_{m-1}(s)z_{m-s}" << endl;
			fout << " = " << f_tilde.show() << "$ \\\\" << endl;
			fout << "$ \\alpha (" << s << ") = S_e(\\tilde{f}) = "
				<< alpha[s].show() << "$ \\\\ \\\\" << endl;
		}

		//==========================================================================================
		// step 2.
		//==========================================================================================

		//---------------------------------------------------------------------------------- 
		// delta'を生成
		//----------------------------------------------------------------------------------
		for (itr_int = sigma[m-1].begin(); itr_int != sigma[m-1].end(); itr_int++) {
			s = (*itr_int);
			if ( InLambda(m-s) && (! alpha[s].IsZero()) ) {
				delta_prime.insert(m-s);
			}
		}

		//---------------------------------------------------------------------------------- 
		//delta _m を生成
		// δ_m = max(δ_{m-1} ∪ δ')
		// 修正: insert_iterator を clear 後に再利用すると無効化されるためやめた
		//----------------------------------------------------------------------------------
		temp_set_int = delta[m-1];
		temp_set_int.insert(delta_prime.begin(), delta_prime.end());
		delta.insert(make_pair(m, maxA(temp_set_int)));
		temp_set_int.clear();

		//---------------------------------------------------------------------------------- 
		// sigma _mを生成
		//----------------------------------------------------------------------------------
		temp_set_int = generate_B(delta[m]);
		sigma.insert(make_pair(m, minA(temp_set_int)));

		//---------------------------------------------------------------------------------- 
		// 表示
		//---------------------------------------------------------------------------------- 
		fout << "------------------------------------- \\\\" << endl;
		fout << "step 2." << endl;
		fout << "\\begin{align*}" << endl;
		fout << "\\sigma_{" << m-1 << "} &=  " << show_set_int(sigma[m-1]) << "\\\\" << endl;
		fout << "\\delta_{" << m-1 << "} &=  " << show_set_int(delta[m-1]) << "\\\\" << endl;
		fout << "\\delta' &= " << show_set_int(delta_prime) << "\\\\" << endl;
		//fout << "B &= " << show_set_int(temp_set_int) << "\\\\" << endl;
		fout << "\\sigma_{" << m << "} &= " << show_set_int(sigma[m]) << "\\\\" << endl;
		fout << "\\delta_{" << m << "} &=  " << show_set_int(delta[m]) << endl;
		fout << "\\end{align*}" << endl;

		//---------------------------------------------------------------------------------- 
		// Bの表示にtemp_set_intを使っているので後片付け
		//---------------------------------------------------------------------------------- 
		temp_set_int.clear();

		//==========================================================================================
		// step 3.
		//==========================================================================================

		//---------------------------------------------------------------------------------- 
		// 表示と変数の準備
		//---------------------------------------------------------------------------------- 
		fout << "------------------------------------- \\\\" << endl;
		fout << "step 3.\\\\" << endl;
		fout << "$ \\delta_{" << m-1 << "} =  " << show_set_int(delta[m]) << "$" << endl;
		G.insert(make_pair(m, temp_map_poly));
		psi.insert(make_pair(m, temp_map_diff));

		for (itr_int = delta[m].begin(); itr_int != delta[m].end(); itr_int++) {
			c = (*itr_int);

			if ( delta[m-1].count(c) == 1) {
				//----------------------------------------------
				//G_m(c)を生成
				//----------------------------------------------
				G[m].insert(make_pair(c, G[m-1][c]));

				//----------------------------------------------
				//\psi _m(c)を生成
				//----------------------------------------------
				psi[m].insert(make_pair(c, psi[m-1][c]));
			}
			else {
				//----------------------------------------------
				//G_m(c)を生成
				// G_m(c) = α(m-c)^{-1} F_{m-1}(m-c)
				//----------------------------------------------
				G[m].insert(make_pair(c, F[m-1][m-c] * (F_8(1)/alpha[m-c])));

				//----------------------------------------------
				//\psi _m(c)を生成
				// 修正: 論文 step3 どおり φ_{m-1}(m-c) を用いる
				// (以前は誤って ψ_{m-1}(m-c) を参照していた)
				// ψ_m(c) = α(m-c)^{-1} φ_{m-1}(m-c)
				//----------------------------------------------
				psi[m].insert(make_pair(c, phi[m-1][m-c] * (F_8(1)/alpha[m-c])));
			}

			// 表示
			fout << "\\begin{align*}" << endl;
			fout << "c & = " << c << "\\\\" << endl;
			fout << "G_{" << m << "}(" << c << ") & = " << G[m][c].show() << "\\\\" << endl;
			//fout << "& \\psi_ {" << m << "}(" << c << ") & = " << psi[m][c].show()  << endl;
			fout << "\\end{align*}" << endl;
		}

		//==========================================================================================
		// step 4.
		//==========================================================================================

		//---------------------------------------------------------------------------------- 
		// 表示と変数の準備
		//---------------------------------------------------------------------------------- 
		fout << "------------------------------------- \\\\" << endl;
		fout << "step 4.\\\\" << endl;
		fout << "$ \\sigma_{" << m << "} = " << show_set_int(sigma[m]) << "$ \\\\" << endl;
		F.insert(make_pair(m, temp_map_poly));
		phi.insert(make_pair(m, temp_map_diff));

		//----------------------------------------------------------------------------------
		// s+a=t をみたす s \in σ_{m-1} と a \in Λ を探す
		// a=0 (すなわち t ∈ σ_{m-1}) を優先する
		//----------------------------------------------------------------------------------
		for (itr_int = sigma[m].begin(); itr_int != sigma[m].end(); itr_int++) {
			t = (*itr_int);
			flag = 0;
			// まず a=0 が可能か確認
			if (sigma[m-1].count(t) == 1) {
				s = t;
				a = 0;
				flag = 1;
			}
			else {
				for (itr_int2 = sigma[m-1].begin(); itr_int2 != sigma[m-1].end(); itr_int2++) {
					s = (*itr_int2);
					a = t - s;
					if (InLambda(a)) {
						flag = 1;
						break;
					}
				}
			}
			//エラー処理(aが見つからなかった時)
			if (flag == 0) {
				cout << "aが存在しない" << endl;
				fout << "\\end{document}" << endl;
				fout.close();
				return 1;
			}

			//----------------------------------------------------------------------------------
			// fと\phi2(論文中では\phiとなっているが)を生成
			//----------------------------------------------------------------------------------
			f = F[m-1][s] * Term(1, a);
			phi2 = (phi[m-1][s] * Term(1, a)).truncation(m-t);

			//----------------------------------------------------------------------------------
			// 表示
			//----------------------------------------------------------------------------------
			fout << "$t = " << t << "$ \\\\" << endl;
			fout << "Find $s \\in \\sigma _{" << m-1 << "} = " 
				<< show_set_int(sigma[m-1]) << "$, $a \\in \\Lambda $" 
				<< "  such that $s + a = t$" << endl;

			fout << "\\begin{align*}" << endl;
			fout << "& s = " << s << " , " << "a = " << a << "\\\\" << endl;
			fout << "& s + a = " << s + a <<"\\\\" << endl;
			fout << "& f = F_{m-1}(s)z_a = " << f.show() << "\\\\" << endl;
			//fout << "\\phi &= " << phi2.show() << endl;
			fout << "\\end{align*}" << endl;

			//----------------------------------------------------------------------------------
			// m-t がgapの場合
			//----------------------------------------------------------------------------------
			if (!InLambda(m-t)) {

				//----------------------------------------------------------------------------------
				// F_m(t) と \phi_m(t) を生成
				//----------------------------------------------------------------------------------
				F[m].insert(make_pair(t, f));
				temp_diff.diff.push_back(D_Term(alpha[s], m-t));
				phi[m].insert(make_pair(t , phi2 + temp_diff));
				temp_diff.diff.clear();

				//----------------------------------------------------------------------------------
				// 表示
				//----------------------------------------------------------------------------------
				fout << "$ m-t = " << m-t << " $ is gap" << "\\\\" << endl;

				fout << "\\begin{align*}" << endl;
				fout << "F_{" << m-1 << "}(" << t << ") & = f = " << F[m][t].show() << "\\\\" << endl;
				//fout << "\\phi _{" << m << "}(" << t << ") & = \\phi + \\alpha (s) \\zeta _{m-t} = "
				//	<< phi[m][t].show() << "\\\\" << endl;
				fout << "\\end{align*}" << endl;
			}

			//----------------------------------------------------------------------------------
			// m-t がnongapで alpha(s) = 0 の場合
			//----------------------------------------------------------------------------------
			else if (alpha[s].IsZero()) {

				//----------------------------------------------------------------------------------
				// F_m(t) と phi_m(t) を生成
				//----------------------------------------------------------------------------------
				F[m].insert(make_pair(t, f));
				phi[m].insert(make_pair(t, phi2));

				//----------------------------------------------------------------------------------
				// 表示
				//----------------------------------------------------------------------------------
				fout << "$m-t = " << m-t << "$ is and $ \\alpha (" << s << ") = "
					<< alpha[s].show() << "$ \\\\" << endl;
				fout << "then $t = s$" << ", $a = " << a << "$ \\\\" << endl;
				
				fout << "\\begin{align*}" << endl;
				fout << "F_{" << m-1 << "}(" << t << ") & = f = " << F[m][t].show() << "\\\\" << endl;
				//fout << "\\phi _{" << m << "}(" << t << ") & = \\phi = " << phi[m][t].show() << endl;
				fout << "\\end{align*}" << endl;
			}

			//----------------------------------------------------------------------------------
			// m-t がnongapで alpha(s) != 0 の場合
			//----------------------------------------------------------------------------------
			else {
				// c - b = m - t となる c ∈ δ_{m-1}, b ∈ Λ を探す
				// b=0 (すなわち m-t ∈ δ_{m-1}) を優先する
				flag = 0;
				if (delta[m-1].count(m - t) == 1) {
					c = m - t;
					b = 0;
					flag = 1;
				}
				else {
					for (itr_int2 = delta[m-1].begin(); itr_int2 != delta[m-1].end(); itr_int2++) {
						c = (*itr_int2);
						b = c - (m - t);
						if (InLambda(b)) {
							flag = 1;
							break;
						}
					}
				}
				if (flag == 0) {
					cout << "bが存在しない" << endl;
					fout << "\\end{document}" << endl;
					fout.close();
					return 1;
				}

				//----------------------------------------------------------------------------------
				// g と psi2(論文中では\psi)を生成
				//----------------------------------------------------------------------------------
				g = G[m-1][c] * Term(1, b);
				psi2 = (psi[m-1][c] * Term(1, b)).truncation(m-s);

				//----------------------------------------------------------------------------------
				// F_m(t) と phim(t) を生成
				//----------------------------------------------------------------------------------
				F[m].insert(make_pair(t, f+ (g*alpha[s])));
				phi[m].insert(make_pair(t, phi2 + (psi2*alpha[s])));

				//----------------------------------------------------------------------------------
				// 表示
				//----------------------------------------------------------------------------------
				fout << "$m-t = " << m-1-t
					<< "$ is nongap and $\\alpha (" << s << ") = "
					<< alpha[s].show() << " \\neq 0$ \\\\" << endl;

				fout << "$c \\in \\delta _{" << m-2 << "} = "
					<< show_set_int(delta[m-1]) <<"$, $b \\in \\Lambda $"
					<< "such that $c - b = m - t$ \\\\" << endl;

				fout << "\\begin{align*}" << endl;
				fout << "c & = " << c << "\\in \\delta _{" << m-1 << "}" << "\\\\" << endl;
				fout << "b & = " << b << "\\in \\Lambda" << "\\\\" << endl;
				fout << "c-b & = " << c-b << "\\\\" << endl;
				fout << "g & = G_{m-1}(c)z_b = " << g.show() << "\\\\" << endl;
				//fout << "\\psi & = " << psi2.show() << "\\\\" << endl;

				fout << "F_{m}(" << t << ") & = f = \\alpha (s) g = "
					<< f.show() << "- (" << alpha[s].show() <<")" << g.show() << "\\\\" << endl;
				fout << "& = "<< F[m][t].show() << "\\\\" << endl;

				//fout << "\\phi _{m}(t) = \\phi - \\alpha (s) \\psi"
				//	phi.show() << "- (" << alpha[s].show << ")" << psi.show() << "\\\\" << endl;
				//fout << "& = " << phi[m][t].show() << endl;
				fout << "\\end{align*}" << endl;
			}
		}

		//---------------------------------------------------------------------------------- 
		// 反復の結果を表示
		//----------------------------------------------------------------------------------
		fout << "=====================================\\\\" << endl;
		fout << "Result of $" << m << "$th iteration. $(m = " << m << ")$" << endl;
		fout << "\\begin{align*}" << endl;
		fout << "\\sigma_ {" << m << "} &=  " << show_set_int(sigma[m]) << "\\\\" << endl;
		fout << "\\delta_ {" << m << "} &=  " << show_set_int(delta[m]) << "\\\\" << endl;
		for (itr_int = sigma[m].begin(); itr_int != sigma[m].end(); itr_int++) {
			fout << "F_{" << m << "}(" << (*itr_int) << ") &= "
				<< F[m][(*itr_int)].show() << "\\\\" << endl;
		}
		for (itr_int = delta[m].begin(); itr_int != delta[m].end(); itr_int++) {
			fout << "G_{" << m << "}(" << (*itr_int) << ") &= "
				<< G[m][(*itr_int)].show() << "\\\\" << endl;
		}
		fout << "\\end{align*}" << endl;
	}

	//============================================================================
	// 結果を表示
	//============================================================================

	fout << "=====================================\\\\" << endl;
	fout << "\t Result\\\\" << endl;
	fout << "=====================================\\\\" << endl;

	cout << "=================================================" << endl;
	cout << "\t Result" << endl;
	cout << "=================================================" << endl;

	fout << "\\begin{align*}" << endl;
	fout << "\\sigma _{M} &= " << show_set_int(sigma[M]) << "\\\\" << endl;
	fout << "\\delta _{M} &= " << show_set_int(delta[M]) << "\\\\" << endl;
	cout << "sigma_M = " << show_set_int(sigma[M]) << endl;
	cout << "delta_M = " << show_set_int(delta[M]) << endl;

	for (itr_int = sigma[M].begin(); itr_int != sigma[M].end(); itr_int++) {
		fout << "F_{M}(" << (*itr_int) << ") &= " << F[M][(*itr_int)].show() << "\\\\" << endl;
		cout << "F_M(" << (*itr_int) << ") = " << F[M][(*itr_int)].show() << endl;
	}

	// error locator イデアルの共通零点 = エラー位置
	fout << "\\end{align*}" << endl;
	fout << "Error locations (common zeros of $F_M(s)$):\\\\" << endl;
	cout << "Error locations (common zeros of F_M):" << endl;

	vector<int> err_idx;
	vector<Point> err_pts;
	i = 0;
	for (itr_point = P.begin(); itr_point != P.end(); itr_point++, i++) {
		flag = 0;
		for (itr_int = sigma[M].begin(); itr_int != sigma[M].end(); itr_int++) {
			if ( ! F[M][(*itr_int)].function((*itr_point)).IsZero() ){
				flag = 1;
				break;
			}
		}
		if (flag == 0) {
			err_idx.push_back(i);
			err_pts.push_back(*itr_point);
			fout << "$P_{" << (i+1) << "} = " << (*itr_point).show() << "$\\\\" << endl;
			cout << "P_" << (i+1) << " = " << (*itr_point).show() << endl;
		}
	}
	if (err_idx.empty()) {
		fout << "(none found)\\\\" << endl;
		cout << "(none found)" << endl;
	}

	//------------------------------------------------------------------------
	// エラー値の復元:
	// 位置 j_1,...,j_t が分かれば, 十分多くの f について
	//   sum_r e_{j_r} f(P_{j_r}) = S_e(f)
	// を解き e を求める (標数2のガウス消去).
	//------------------------------------------------------------------------
	if (!err_idx.empty()) {
		int t_err = (int)err_idx.size();
		// 方程式に使う基底関数 z_u (u ∈ Λ, 個数 >= t)
		vector<int> basis_u;
		for (int u = 0; (int)basis_u.size() < t_err + 3; u++) {
			if (InLambda(u)) {
				basis_u.push_back(u);
			}
		}
		int n_eq = (int)basis_u.size();

		// 拡大係数行列 A[n_eq][t_err+1]: 右辺がシンドローム
		vector<vector<F_8> > A(n_eq, vector<F_8>(t_err + 1, F_8(0)));
		for (int row = 0; row < n_eq; row++) {
			Term basis_term(1, basis_u[row]);
			for (int col = 0; col < t_err; col++) {
				A[row][col] = basis_term.function(err_pts[col]);
			}
			A[row][t_err] = Syndrome(P, error, basis_term);
		}

		// ガウス消去 (部分ピボット)
		int rank = 0;
		vector<int> pivot_col(t_err, -1);
		for (int col = 0; col < t_err && rank < n_eq; col++) {
			int piv = -1;
			for (int row = rank; row < n_eq; row++) {
				if (!A[row][col].IsZero()) {
					piv = row;
					break;
				}
			}
			if (piv < 0) {
				continue;
			}
			swap(A[rank], A[piv]);
			F_8 inv = F_8(1) / A[rank][col];
			for (int j = col; j <= t_err; j++) {
				A[rank][j] = A[rank][j] * inv;
			}
			for (int row = 0; row < n_eq; row++) {
				if (row == rank || A[row][col].IsZero()) {
					continue;
				}
				F_8 factor = A[row][col];
				for (int j = col; j <= t_err; j++) {
					A[row][j] = A[row][j] + factor * A[rank][j];
				}
			}
			pivot_col[col] = rank;
			rank++;
		}

		vector<F_8> recovered(t_err, F_8(0));
		for (int col = 0; col < t_err; col++) {
			if (pivot_col[col] >= 0) {
				recovered[col] = A[pivot_col[col]][t_err];
			}
		}

		fout << "Recovered error values:\\\\" << endl;
		cout << "Recovered error values:" << endl;
		for (int r = 0; r < t_err; r++) {
			fout << "$e_{" << (err_idx[r] + 1) << "} = " << recovered[r].show()
				<< "$\\quad (true: " << error[err_idx[r]].show() << ")\\\\" << endl;
			cout << "e_" << (err_idx[r] + 1) << " = " << recovered[r].show()
				<< "  (true: " << error[err_idx[r]].show() << ")" << endl;
		}
	}

	fout << "\\end{document}" << endl;
	//ファイルを閉じる
	fout.close();

	return 0;
}
