clear

%LEITURA DOS AUDIOS -----------------------------------------------
[voz,fs] = audioread('AMOSTRA.wav'); %carrega o áudio voz_audio.wav
[ruido,fs2] = audioread('horse.wav'); %carrega ruido
ruido = [ruido;ruido;ruido;ruido;ruido;ruido;ruido]; %ADICIONANDO RUIDO
voz = voz + ruido(1:382080);
%------------------------------------------------------------------


%------------------------------------------
sound(voz,fs);  % EXECUCAO DA VOZ COM RUIDO
pause(8);       % PAUSA
%------------------------------------------


%PLOTAR AUDIO SEM FILTRO NO DOMINIO DO TEMPO
subplot(421);   
plot(voz);
title('Voz SEM filtro no domínio do tempo');
xlabel('Tempo(s)');
ylabel('Amplitude');
%------------------------------------------

%PLOTAR AUDIO SEM FILTRO NO DOMINIO DA FREQUENCIA -----------
subplot(422);
N = length(voz);
k = 0 : N-1;
T = N / fs;
freq = k / T;
sinalDominioDafrequencia= fft(voz) / (N/2);
corte = ceil(N/2);
sinalDominioDafrequencia = sinalDominioDafrequencia(1:corte);
plot(freq(1:corte),abs(sinalDominioDafrequencia));
title('Voz SEM filtro no domínio da frequência');
%------------------------------------------------------------


% FILTRO ANALOGICO BUTTERWORTH ------
fc = 1150; %frequência de CORTE PARA O FILTRO
[b,a] = butter(7,fc/(fs/2)); % CALCULO DOS CO
voz_filtrada = filter(b,a,voz);
% -----------------------------------


% PLOTAR AUDIO FILTRADO NO DOMINIO DO TEMPO ------ 
subplot(423);
plot(voz_filtrada);
title('Voz FILTRADA no domínio do tempo');
xlabel('Tempo(s)');
ylabel('Amplitude');
% -------------------------------------------------


%PLOTAR AUDIO FILTRADOO NO DOMINIO DA FREQUENCIA ---
subplot(424);
N = length(voz_filtrada);
k = 0 : N-1;
T = N / fs;
freq = k / T;
sinalDominioDafrequencia= fft(voz_filtrada) / (N/2);
corte = ceil(N/2);
sinalDominioDafrequencia = sinalDominioDafrequencia(1:corte);
plot(freq(1:corte),abs(sinalDominioDafrequencia));
title('Voz FILTRADA no domínio da frequência');
%----------------------------------------------------


%-----------------------------------------------------------
sound(voz_filtrada,fs); %EXECUCAO DO SINAL FILTRADO
%-----------------------------------------------------------