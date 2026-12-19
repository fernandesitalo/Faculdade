
t = -5 : 0.3 : 5;

[N,M] = size(t);

for i = 1 : M
    if t(i) >= 0
        y(i) = 1;
    else
        y(i) = 0;
    end
end

stem(t,y);