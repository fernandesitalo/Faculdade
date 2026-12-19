
incremento = 0.0001;
L = 0;
R = 4;

t = L : incremento : R;

% N linhas e M colunas
[N,M] = size(t);

for i = 1 : M
    y(i) = cos(2*pi*t(i)).^2;
end

plot(t,y)
title('f(x) = cos^2(2*pi*t) | x no Intervalo de [-0,4]')
xlabel('t')
ylabel('cos^2(2*pi*t)')
