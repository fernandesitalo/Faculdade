function fig = Limiarizacao(mat,vale)
% vale : vem do seu histograma
% e um 'pico' inverso no histograma

[L,C] = size(mat);

PRETO = 0;
BRANCO = 255;

for i = 1 : L
    for j = 1 : C
        if mat(i,j) > vale
            mat(i,j) = BRANCO;
        else 
            mat(i,j) = PRETO;
        end
    end
end

fig = mat;
