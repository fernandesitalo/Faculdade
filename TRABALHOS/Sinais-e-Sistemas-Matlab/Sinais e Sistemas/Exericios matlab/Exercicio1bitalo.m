
incremento = 0.1;

x = -3: incremento :3;

[N,M] = size(x);

for i = 1 : M
    y(i) = x(i)*x(i) - 2*x(i) + 4;
end

plot(x,y)
title('f(x) = x^2  + 2x - 4 | x no Intervalo de [-3,3]')
xlabel('x')
ylabel('y')
