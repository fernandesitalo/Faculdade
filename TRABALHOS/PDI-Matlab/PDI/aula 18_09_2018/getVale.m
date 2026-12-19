function vales = getVale(mat)
[L,C] = size(mat);

for i = 1 : 256
    freq(i) = 0;  % eixo y para plota a imagem
end

offset = 1; % cor zero, posição zero nao existe
for i = 1 : L
    for j = 1 : C
        freq(mat(i,j)+offset) =  freq(mat(i,j)+offset)  + 1;
    end
end
cnt = 1;

%
for i = 2 : 255
    if freq(i-1) >  freq(i) && freq(i+1) >= freq(i)
        vales(cnt) = i;
        cnt = cnt + 1;
    end
end


        