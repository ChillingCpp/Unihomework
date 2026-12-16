# tổng ôn matlab

câu lệnh cơ bản

if cond

end

for i in 1:n

end

while cond

end

try

catch

end

f = @(x) 2 .* x
các dấu : ./ .* + - .^

so sánh không bằng : a ~= b

plot(f1, x1, f2, x2,....);

double()
string()

exp(x) // e^x
log(x) // ln(x)
log10(x) // log10(x)
log2(x) // log2(x)


## symbolic

syms x k ....
f = 2 * x

subs(f, x, 2) // tính f(2)
limit(f, x, 2, 'left') // lim bên trái
limit(f, x, 2, 'right') // lim bên phải
limit(f, x, 2) // lim 
simplify(f); // lược giản f 
limit((subs(f, x, x + h) - subs(f, x, x)) / h, h, 0); // đạo hàm định nghĩa
diff(f, x); // đạo hàm
diff(f, x, n); // đạo hàm cấp n

int(f, x) // nguyên hàm
int(f, x, a, b) // tích phân từ [a, b] của f(x)

n = 30;
a = 0;
b = 1;
dx = (b - a) /n;
I = symsum(subs(f, x, a + (k-1) * dx), k, 1, n) * dx; // xấp xỉ riemann trái với n = 30 đoạn [0, 1] của f(x)

f = sin(x);
T = taylor(f, a, 'ExpansionPoint', a, 'Order', n + 1); // taylor bậc n tại tâm a của f(x)
