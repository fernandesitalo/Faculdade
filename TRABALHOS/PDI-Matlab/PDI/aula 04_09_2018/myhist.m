function fig = myhist(mat,cor)

[L,C] = size(mat);

for i = 1 : 256
    tcinza(i) = i; % eixo x para plotar a imagem
    freq(i) = 0;  % eixo y para plota a imagem
end

offset = 1; % cor zero, posição zero nao existe

for i = 1 : L
    for j = 1 : C
        freq(mat(i,j)+offset) =  freq(mat(i,j)+offset)  + 1;
    end
end

fig = stem(tcinza,freq,cor,'*');



    