t = -5 : 0.2 : 5;

[N,M] = size(t);

for i = 1 : M
    if t(i) >= 0
        y(i) = 0.9^t(i);
    else
        y(i) = 0;
    end
end

stem(t,y);
title('grafico')
xlabel('x')
ylabel('y')