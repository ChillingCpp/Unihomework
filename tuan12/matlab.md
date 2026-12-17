# tổng ôn matlab

- câu lệnh cơ bản

- if cond

- elseif cond

- else

- end

- for i in 1:n

- end

- while cond

- end

- try

- catch

- end

- f = @(x) 2 .* x
- các dấu : ./ .* + - .^

- so sánh không bằng : a ~= b

- plot(x1, f1(x1), x2, f2(x2),....);

- double()
- string()
- disp() : output chỉ text, disp([])
- input() : nhận input
- exp(x) // e^x
- log(x) // ln(x)
- log10(x) // log10(x)
- log2(x) // log2(x)


## symbolic

- syms x k .... g(x)
- f = 2 * x
- g(x) = 3^x /// trick khai báo như hàm số
- f = piecewise(cond1, f1, cond2, f2);
- subs(f, x, 2) // tính f(2)

- limit(f, x, 2, 'left') // lim bên trái
- limit(f, x, 2, 'right') // lim bên phải
- limit(f, x, 2) // lim 

- simplify(f); // lược giản f 

- limit((subs(f, x, x + h) - subs(f, x, x)) / h, h, 0); // đạo hàm định nghĩa
- diff(f, x); // đạo hàm
- diff(f, x, n); // đạo hàm cấp n

- int(f, x) // nguyên hàm
- int(f, x, a, b) // tích phân từ [a, b] của f(x)

- n = 30;
- a = 0;
- b = 1;
- dx = (b - a) /n;
- I = symsum(subs(f, x, a + (k-1) * dx), k, 1, n) * dx; // xấp xỉ riemann trái với n = 30 đoạn [0, 1] của f(x)

- f = sin(x);
- T = taylor(f, x, 'ExpansionPoint', a, 'Order', n + 1); // taylor bậc n tại tâm a của f(x)

- nf = matlabFunction(f, 'Vars', x); // chuyển hàm symbolic thành hàm matlab, sử dụng với plot và vector x

- x = 0:0.01:20
- g = @(x) 3.*x + 2;

- plot(x, g(x), x, nf(x))
- hold on
- fplot(f, [-20 20]) // vẽ hàm symbolic f(x) từ [-20 20]
- hold on
- fplot(f, [-20 20]) // vẽ thêm hàm symbolic f(x) từ [-20 20]
- xlabel('x')
- ylabel('f(x)')
- ylim([-20 20])
- title('du ma may')
- legend('dsf', 'dfs')
- grid on
- hold off
