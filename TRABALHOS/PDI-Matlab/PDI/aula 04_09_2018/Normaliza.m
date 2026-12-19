function N = Normaliza(mat)

[L,C] = size(mat);
minimo = inf;
maximo = -inf;

for i = 1 : L
    for j = 1 : C
        minimo = min(minimo,mat(i,j));
        maximo = max(maximo,mat(i,j));
    end
end

for i = 1 : L
    for j = 1 : C
        N(i,j) = 255 / (maximo-minimo) * mat(i,j) - minimo;
    end
end
