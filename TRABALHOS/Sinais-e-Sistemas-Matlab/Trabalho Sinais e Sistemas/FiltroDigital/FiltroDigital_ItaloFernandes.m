clear

% LEITURA DOS AUDIOS -------------------------------------------------
[voz,fs] = audioread('AMOSTRA.wav'); %carrega o áudio 
[ruido,fs2] = audioread('horse.wav');
ruido = [ruido;ruido;ruido;ruido;ruido;ruido;ruido];
voz = voz + ruido(1:382080); % adiciona ruido
% ------------------------------------------------------------------

% EXECUTA VOZ ORIGINAL E PAUSA ... 
sound(voz,fs);
pause(8);
% --------------------------------

%PLOTA AUDIO ORIGINAL COM RUIDO NO DOMINIO DO TEMPO
subplot(421);
plot(voz);
title('Voz sem filtro no domínio do tempo');
xlabel('Tempo(s)');
ylabel('Amplitude');
%--------------------------------------------------


%PLOTA AUDIO ORIGINAL COM RUIDO NO DOMINIO DA FREQUENCIA----------
subplot(422);
N = length(voz);
k = 0 : N-1;
T = N / fs;
freq = k / T;
sinalDominioDafrequencia= fft(voz) / (N/2);
corte = ceil(N/2);
sinalDominioDafrequencia = sinalDominioDafrequencia(1:corte);
plot(freq(1:corte),abs(sinalDominioDafrequencia))
title('Voz sem filtro no domínio da frequência');
% ---------------------------------------------------------------


% CALCULO DOS PARAMENTROS DO FILTRO DIGITAL - JANELA HANNING
fpass = 900;     %frequência de passagem
fstop = 2500;    %frequência de parada

wp = (fpass/(fs/2))*pi;     %frequência angular relacionada à frequência de passagem
ws = (fstop/(fs/2))*pi;  %frequência angular relacionada à frequência de parada

wt = ws - wp;        %frequência de transição
wc = (ws + wp)/2;    %frequência de corte ou frequência de canto

M = ceil((6.2*pi/wt)) + 1; %comprimento do filtro
alpha = (M-1)/2;
n = [0:1:(M-1)];
m = n - alpha + eps;
hd = sin(wc*m) ./ (pi*m);
w_han = hann(M)';    %janela
h = hd.*w_han;       %Hanning
    % Multiplicação em forma de convolução da janela com o áudio original
    % retirando as frequências indesejadas
voz_filtrada = conv(h, voz); 
%--------------------------------------------------------------------------

% PLOTAR VOZ FILTRADA DO DOMINIO DO TEMPO ---------------------------------
subplot(423);
plot(voz_filtrada);
title('Voz filtrada no domínio do tempo');
xlabel('Tempo(s)');
ylabel('Amplitude');
%--------------------------------------------------------------------------

% PLOTAR VOZ FILTRADA DO DOMINIO DA FREQUENCIA ----------------------------
subplot(424);
N = length(voz_filtrada);
k = 0 : N-1;
T = N / fs;
freq = k / T;
sinalDominioDafrequencia= fft(voz_filtrada) / (N/2);
corte = ceil(N/2);
sinalDominioDafrequencia = sinalDominioDafrequencia(1:corte);
plot(freq(1:corte),abs(sinalDominioDafrequencia))
title('Voz filtrada no domínio da frequência');
% -------------------------------------------------------------------------

% ------------------------------------------------------------
sound(voz_filtrada,fs);
% ------------------------------------------------------------