---DROP TABLE Tab_categorias_video cascade;

CREATE TABLE Tab_categorias_video
    (codigoCategoria	 	CHAR(1)      NOT NULL PRIMARY KEY, 
     prazoLocacaoCategoria	NUMERIC(2)   NOT NULL,
     valorLocacaoDVDCategoria	NUMERIC(4,2) NOT NULL,
     valorLocacaoBluCategoria   NUMERIC(4,2) NOT NULL,	
     CONSTRAINT codigoCategoria_ck CHECK(codigoCategoria in ('L','C','P')));

---DROP TABLE Tab_titulos_video cascade;

CREATE TABLE Tab_titulos_video
    (codigoTitulo		NUMERIC(5)   NOT NULL PRIMARY KEY,	
     nomeTitulo	 		VARCHAR(200) NOT NULL,
     anoTitulo 			NUMERIC(4)   NOT NULL,
     duracaoTitulo		NUMERIC(4)   NOT NULL);

---DROP TABLE Tab_filmes cascade;

CREATE TABLE Tab_filmes
    (tituloFilme		NUMERIC(5)   NOT NULL PRIMARY KEY,
     generoFilme		CHAR(1)	     NOT NULL,
     CONSTRAINT generoFilme_ck 	CHECK(generoFilme in ('C','D','I','S','T')),
     CONSTRAINT filme_titulo_fk	FOREIGN KEY (tituloFilme)
     				REFERENCES Tab_titulos_video (codigoTitulo));	

---DROP TABLE Tab_atores_filmes cascade;

CREATE TABLE Tab_atores_filmes
    (tituloFilme	 	NUMERIC(5)   NOT NULL,
     ator 			VARCHAR(100)  NOT NULL,
     CONSTRAINT ator_filme_fk 
				FOREIGN KEY (tituloFilme)
     				REFERENCES Tab_filmes (tituloFilme),
     CONSTRAINT ator_filme_pk 	PRIMARY KEY (tituloFilme,ator));

---DROP TABLE Tab_diretores_filmes cascade;

CREATE TABLE Tab_diretores_filmes
    (tituloFilme		NUMERIC(5)   NOT NULL,
     diretor			VARCHAR(100) NOT NULL,
     CONSTRAINT diretor_filme_fk 
				FOREIGN KEY (tituloFilme)
     				REFERENCES Tab_filmes (tituloFilme),
     CONSTRAINT diretor_filme_pk PRIMARY KEY (tituloFilme,diretor));

---DROP TABLE Tab_shows cascade;

CREATE TABLE Tab_shows
    (tituloShow			NUMERIC(5)   NOT NULL PRIMARY KEY,
     generoMusicalShow		CHAR(1)	     NOT NULL,
     qtdMusicas			NUMERIC(2)   NOT NULL,
     CONSTRAINT generoShow_ck 	CHECK(generoMusicalShow in ('R','S','C','P')),
     CONSTRAINT show_titulo_fk	FOREIGN KEY (tituloShow)
     				REFERENCES Tab_titulos_video (codigoTitulo));	

---DROP TABLE Tab_artistas_shows cascade;

CREATE TABLE Tab_artistas_shows
    (tituloShow	 		NUMERIC(5)    NOT NULL,
     artista 			VARCHAR(100)  NOT NULL,
     CONSTRAINT artista_show_fk 
				FOREIGN KEY (tituloShow)
     				REFERENCES Tab_shows (tituloShow),
     CONSTRAINT artista_show_pk PRIMARY KEY (tituloShow,artista));

---DROP TABLE Tab_documentarios cascade;

CREATE TABLE Tab_documentarios
    (tituloDocumentario		NUMERIC(5)   NOT NULL PRIMARY KEY,
     assuntoDocumentario	VARCHAR(100) NOT NULL,
     localDocumentario		VARCHAR(100) NOT NULL);
     
---DROP TABLE Tab_titulos_categorias cascade;

CREATE TABLE Tab_titulos_categorias
    (titulo			NUMERIC(5)   NOT NULL,	
     categoria	 		CHAR(1)	     NOT NULL,
     data_ini_vigencia		date	     NOT NULL,
     data_fim_vigencia		date	     NULL,
     CONSTRAINT titulo_categoria_pk
				primary key (titulo, categoria, data_ini_vigencia),
     CONSTRAINT titulo_cat_fk1 	FOREIGN KEY (titulo)
     				REFERENCES Tab_titulos_video (codigoTitulo),	
     CONSTRAINT titulo_cat_fk2
				FOREIGN KEY (categoria)
     				REFERENCES Tab_categorias_video (codigoCategoria));

---DROP TABLE Tab_lojas cascade;

CREATE TABLE Tab_lojas
    (codigoLoja	 		NUMERIC(2)   NOT NULL PRIMARY KEY,
     nomeLoja 			VARCHAR(40)  NOT NULL UNIQUE,
     enderecoLoja		VARCHAR(200) NOT NULL,
     gerenteLoja		NUMERIC(4)   NOT NULL UNIQUE);

---DROP TABLE Tab_telefones_lojas cascade;

CREATE TABLE Tab_telefones_lojas
    (codigoLoja			NUMERIC(2)   NOT NULL,
     telefoneLoja	 	NUMERIC(10)  NOT NULL,
     CONSTRAINT telefone_loja_fk 
				FOREIGN KEY (codigoLoja)
     				REFERENCES Tab_lojas (codigoLoja),
     CONSTRAINT telefone_loja_pk PRIMARY KEY (codigoloja,telefoneLoja));
    
---DROP TABLE Tab_clientes cascade;

CREATE TABLE Tab_clientes
    (codigoCliente	 	NUMERIC(5)   NOT NULL PRIMARY KEY,
     nomeCliente	 	VARCHAR(40)  NOT NULL,
     identidadeCliente 		VARCHAR(12)  NULL UNIQUE,
     cpfCliente			NUMERIC(11)  NULL UNIQUE,
     enderecoResidencialCliente	VARCHAR(200) NOT NULL,
     enderecoComercialCliente	VARCHAR(200) NOT NULL,
     sexoCliente		CHAR(1)      NOT NULL,
     estadoCivilCliente		CHAR(1)      NOT NULL,
     dataNascimentoCliente	DATE         NOT NULL,
     grauEscolaridadeCliente	CHAR(1)      NOT NULL,
     rendaMensalCliente		NUMERIC(7,2) NULL,
     profissaoCliente		VARCHAR(50)  NULL,
     CONSTRAINT sexo_ck 	CHECK(sexoCliente in ('M','F')),
     CONSTRAINT estadoCivil_ck 	CHECK(estadoCivilCliente in ('C','S','D','V')),
     CONSTRAINT grauEscolar_ck CHECK(grauEscolaridadeCliente in ('F','M','S')));

---DROP TABLE Tab_telefones_clientes cascade;

CREATE TABLE Tab_telefones_clientes
    (codigoCliente		NUMERIC(5)   NOT NULL,
     telefoneCliente	 	NUMERIC(10)  NOT NULL,
     CONSTRAINT telefone_cliente_fk 
				FOREIGN KEY (codigoCliente)
     				REFERENCES Tab_clientes (codigoCliente),
     CONSTRAINT telefone_cliente_pk PRIMARY KEY (codigoCliente,telefoneCliente));
    
       
---DROP TABLE Tab_copias_video cascade;
     
CREATE TABLE Tab_copias_video
    (numeroCopia		NUMERIC(3) NOT NULL PRIMARY KEY,
     tituloCopia		NUMERIC(5) NOT NULL,
     lojaCopia 			NUMERIC(2) NOT NULL,
     secaoCopia			CHAR(1)    NOT NULL,
     prateleiraCopia		NUMERIC(2) NOT NULL,
     tipoCopia			CHAR(3)    NOT NULL,
     situacaoCopia              CHAR(3)    NOT NULL,
     CONSTRAINT copia_titulo_fk FOREIGN KEY (tituloCopia)
     				REFERENCES Tab_titulos_video (codigoTitulo),
     CONSTRAINT copia_loja_fk 	FOREIGN KEY (lojaCopia)
     				REFERENCES Tab_lojas (codigoLoja),
     CONSTRAINT tipoCopia_ck 	CHECK(tipoCopia in ('DVD','BLU')),
     CONSTRAINT situacaoCopia_ck CHECK(situacaoCopia in ('DIS','LOC','DAN','EXT')));

---DROP TABLE Tab_gerentes cascade;
     
CREATE TABLE Tab_gerentes
    (matriculaGerente		NUMERIC(4) NOT NULL PRIMARY KEY,
     nomeGerente 		VARCHAR(40)NOT NULL,
     lojaGerente		NUMERIC(2) NOT NULL UNIQUE,
     CONSTRAINT gerente_loja_fk FOREIGN KEY (lojaGerente)
     				REFERENCES Tab_lojas(codigoLoja));

---DROP TABLE Tab_atendentes cascade;

CREATE TABLE Tab_atendentes
    (matriculaAtendente		NUMERIC(4) NOT NULL PRIMARY KEY,
     nomeAtendente 		VARCHAR(40)NOT NULL,
     lojaAtendente		NUMERIC(2) NOT NULL,
     CONSTRAINT atendente_loja_fk 
				FOREIGN KEY (lojaAtendente)
     				REFERENCES Tab_lojas(codigoLoja));

---DROP TABLE Tab_transacoes_locadora cascade;

CREATE TABLE Tab_transacoes_locadora
    (numeroTransacao 		NUMERIC(5) NOT NULL PRIMARY KEY,
     dataTransacao 			DATE NOT NULL,
     horarioTransacao 		TIME NOT NULL,
     clienteTransacao	 	NUMERIC(5) NOT NULL,
     atendenteTransacao		NUMERIC(4) NOT NULL,
     CONSTRAINT transacao_cliente_fk 
				FOREIGN KEY (clienteTransacao)
     				REFERENCES  Tab_clientes (codigoCliente),
     CONSTRAINT transacao_atendente_fk 
				FOREIGN KEY (atendenteTransacao)
				REFERENCES Tab_atendentes (matriculaAtendente));

---DROP TABLE Tab_locacoes cascade;

CREATE TABLE Tab_locacoes
    (transacaoLocacao 		NUMERIC(5) NOT NULL PRIMARY KEY,
     valorTotalLocacao		NUMERIC(5,2) NOT NULL,
     saldoDevedorLocacao	NUMERIC(5,2) NOT NULL,
     CONSTRAINT locacao_transacao_fk 
				FOREIGN KEY (transacaoLocacao)
     				REFERENCES Tab_transacoes_locadora (numeroTransacao));

---DROP TABLE Tab_reservas cascade;

CREATE TABLE Tab_reservas
    (transacaoReserva 		NUMERIC(5) NOT NULL PRIMARY KEY,
     valorTotalReserva 		NUMERIC(5,2) NOT NULL,
     CONSTRAINT reserva_transacao_fk 
				FOREIGN KEY (transacaoReserva)
     				REFERENCES  Tab_transacoes_locadora (numeroTransacao));

---DROP TABLE Tab_devolucoes cascade;

CREATE TABLE Tab_devolucoes
    (transacaoDevolucao		NUMERIC(5) NOT NULL PRIMARY KEY,
     CONSTRAINT devolucao_transacao_fk 
				FOREIGN KEY (transacaoDevolucao)
     				REFERENCES  Tab_transacoes_locadora (numeroTransacao));


---DROP TABLE Tab_itens_reservas cascade;

CREATE TABLE Tab_itens_reservas
    (transacaoReserva 		NUMERIC(5) NOT NULL,
     numeroItemReserva 	      	NUMERIC(2) NOT NULL,
     valorReserva 		NUMERIC(5,2) NOT NULL,
     dataReservada 		DATE 	     NOT NULL,
     copiaReservada 		NUMERIC(3) NOT NULL,
     CONSTRAINT item_reserva_fk 
				FOREIGN KEY (transacaoReserva)
     				REFERENCES Tab_reservas (transacaoReserva),
     CONSTRAINT item_reserva_copia_fk 
				FOREIGN KEY (copiaReservada)
     				REFERENCES Tab_copias_video(numeroCopia),
     CONSTRAINT item_reserva_pk PRIMARY KEY (transacaoReserva,numeroItemReserva));
     
---DROP TABLE Tab_itens_locacoes cascade;     

CREATE TABLE Tab_itens_locacoes
    (transacaoLocacao 		NUMERIC(5) NOT NULL,
     numeroItemLocacao	 	NUMERIC(2) NOT NULL,
     copiaLocada			NUMERIC(3) NOT NULL,
     valorLocacaoItem 		NUMERIC(4,2) NOT NULL,
     dataPrevistaDevolucaoItem 	DATE NOT NULL,
     dataRealDevolucaoItem 	DATE NULL,
     valorMultaAtrasoDevolItem	NUMERIC(4,2) NULL,
     valorMultaDanosDevolItem	NUMERIC(4,2) NULL,
     transacaoReserva 		NUMERIC(5) NULL,
     numeroItemReserva 		NUMERIC(3) NULL,
     transacaoDevolucao		NUMERIC(5) NULL,
     CONSTRAINT item_locacao_pk  PRIMARY KEY (transacaoLocacao,numeroItemLocacao),
     CONSTRAINT item_locacao_fk  FOREIGN KEY (transacaoLocacao) 	REFERENCES Tab_locacoes (transacaoLocacao),
     CONSTRAINT item_locacao_copia_fk  FOREIGN KEY (copiaLocada)   REFERENCES Tab_copias_Video (numeroCopia),
     CONSTRAINT item_locacao_devolucao_fk  FOREIGN KEY (transacaoDevolucao) REFERENCES Tab_Devolucoes (transacaoDevolucao),
     CONSTRAINT item_locacao_item_reserva_fk FOREIGN KEY (transacaoReserva,numeroItemReserva)
													REFERENCES Tab_itens_reservas (transacaoReserva,numeroItemReserva),
     
     CONSTRAINT item_locacao_item_reserva_uk UNIQUE (transacaoReserva,numeroItemReserva));

     
---DROP TABLE Tab_pagamentos_locacoes cascade;     

CREATE TABLE Tab_pagamentos_locacoes
    (transacaoLocacao 		NUMERIC(5) NOT NULL,
     numeroPagtoLocacao	 	NUMERIC(2) NOT NULL,
     dataPagtoLocacao		DATE       NOT NULL,
     horarioPagtoLocacao	TIME	   NOT NULL,
     valorPagtoLocacao 		NUMERIC(5,2) NOT NULL,
     CONSTRAINT pgto_locacao_fk 
				FOREIGN KEY (transacaoLocacao)
     				REFERENCES Tab_locacoes (transacaoLocacao),
     CONSTRAINT pagto_locacao_pk 
				PRIMARY KEY (transacaoLocacao,numeroPagtoLocacao));
				
				
				
				







--- 1. Obter relação das lojas da locadora contendo código, nome e 
--- endereço da loja. A relação deve ser ordenada por código da loja.

SELECT codigoLoja,nomeLoja,enderecoLoja
FROM Tab_lojas
ORDER BY codigoLoja



--- 2. Obter relação de vídeos que estão atualmente associadas à 
--- categoria de lançamento. A relação deve conter o número do título, o 
--- nome do título e o ano do lançamento. A relação dever ser classificada 
--- por ano de lançamento e nome do título.
	
	
SELECT codigoTitulo,nomeTitulo,anoTitulo
FROM Tab_titulos_video as tv INNER JOIN Tab_titulos_categorias as tc
ON tv.codigoTitulo = tc.titulo 
WHERE tc.categoria = 'L'  AND data_ini_vigencia <= NOW()::DATE AND data_fim_vigencia >= NOW()::DATE
ORDER BY anoTitulo,nomeTitulo


--- 3. clientes que já alugaram filmes e shows
--- codigo/nome do cliente ordenada pelo codigo do cliente

-- ser ordenada pelo código do cliente

SELECT codigoCliente,nomeCliente		
FROM Tab_clientes as cl 
	 INNER JOIN Tab_transacoes_locadora as tr ON cl.codigoCliente = tr.clienteTransacao -- somente clientes que fizeram transacao
	 INNER JOIN Tab_locacoes as lc ON lc.transacaoLocacao = tr.numeroTransacao -- somente transacoes de locacao
	 INNER JOIN Tab_itens_locacoes as il ON il.transacaoLocacao = tr.numeroTransacao -- somente item de certa locacao
	 INNER JOIN Tab_copias_video as cv ON cv.numeroCopia = il.copiaLocada -- somente as copias da locacao
	 INNER JOIN Tab_filmes as f ON cv.tituloCopia = f.tituloFilme  -- somente as locacoes que tem filme
	 INNER JOIN Tab_shows as s ON cv.tituloCopia = s.tituloShow    -- somente as locacoes que tem show
	 ORDER BY codigoCliente
-- NOW()::DATE

-- 4. filme de comedia.

SELECT nomeTitulo,anoTitulo,generoFilme,diretor,ator
FROM Tab_filmes.f
	INNER JOIN Tab_titulos_video.tv ON f.tituloFilme = tv.codigoTitulo AND f.generoFilme = 'C'
	INNER JOIN Tab_diretores_filmes.df ON tv.codigoTitulo = df.tituloFilme
	INNER JOIN Tab_atores_filmes.af ON tv.codigoTitulo = af.tituloFilme 
	ORDER anoTitulo DESC, nomeTitulo ASC


-- 5. titulo disponiveis em BLURAY
-- nome/anolanc/numeroCopia/nomeloja/   order nomeloja,nomevideo

SELECT nomeTitulo,anoTitulo,numeroCopia,nomeLoja
FROM Tab_titulos_video as tv 
	INNER JOIN Tab_copias_video as cv ON tv.codigoTitulo = cv.tituloCopia
	INNER JOIN Tab_lojas as l ON cv.lojaCopia = l.codigoLoja
	ORDER BY nomeLoja,nomeTitulo


-- 6 Copias de video locadas e ainda nao devolvidas 
-- codigoCopia/nomeTitulo/nomeCliente/dataprevistaDevolucao/qtdDiasAtraso       order diasAtraso/codigoCopia

SELECT  numeroCopia,nomeTitulo,nomeCliente,dataPrevistaDevolucaoItem,(NOW()::DATE - dataPrevistaDevolucaoItem) AS DIAS_ATRASO
FROM Tab_itens_locacoes as il
	INNER JOIN Tab_transacoes_locadora as tl ON il.transacaoLocacao = tl.numeroTransacao AND il.dataPrevistaDevolucaoItem < NOW()::DATE AND il.dataRealDevolucaoItem = null
	INNER JOIN Tab_clientes as cl ON cl.codigoCliente = tl.clienteTransacao
	INNER JOIN Tab_copias_video as cv ON il.copiaLocada = cv.numeroCopia AND cv.situacaoCopia = 'LOC'
	INNER JOIN Tab_titulos_video as tv ON tv.codigoTitulo = cv.tituloCopia
	ORDER BY DIAS_ATRASO ASC ,numeroCopia ASC



-- 7. clientes que já fizeram mais de 20 locacoes em 2015
-- nomeClientes e a quantidade de locacoes feitas  order qtdLocacoes desc, nomedoCliente asc
	
SELECT nomeCliente,count(*) as QTD_LOCACOES
FROM  Tab_transacoes_locadora as tl
	INNER JOIN Tab_locacoes as loc ON tl.numeroTransacao = loc.transacaoLocacao AND date_part('year',tl.dataTransacao) = 2015
	INNER JOIN  Tab_clientes as cli ON cli.codigoCliente =tl.clienteTransacao
	GROUP BY codigoCliente
	HAVING count(*) > 20
	ORDER BY QTD_LOCACOES DESC, nomeCliente ASC;
	
-- 8. Obter relação de clientes devolveram cópias de vídeo com com defeito. 
-- nome do cliente, OKOKOKOKOKOKOK
-- número da loca   OKOKOKOKOKOKOK
-- nome do atendente que registrou a devolução, 
-- código da cópia danificada,
-- data em que a devolução aconteceu,
-- valor da locação da cópia,
-- valor da multa cobrada pela entrega da cópia com defeito. 
---------- A relação deve ser ordenada por nome do cliente e código da cópia.

-- cópias de vídeo com com defeito. 
SELECT nomeCliente,transacaoLocacao,DEV.AtendenteTransacao,copiaLocada,dataRealDevolucaoItem,valorLocacaoItem,valorMultaDanosDevolItem
FROM Tab_itens_locacoes as il
	INNER JOIN Tab_transacoes_locadora as tl ON tl.numeroTransacao = il.transacaoLocacao
	INNER JOIN Tab_clientes as cli ON cli.codigoCliente = tl.clienteTransacao
	INNER JOIN Tab_transacoes_locadora as DEV ON DEV.numeroTransacao = il.transacaoDevolucao
	WHERE valorMultaAtrasoDevolItem IS NOT NULL
	ORDER BY nomeCliente, copiaLocada;



-- 9. Clientes que nunca locara titulo de Show
-- CodigoCliente/NomeCliente/telefones

SELECT cli.codigoCliente,nomeCliente,telefoneCliente
FROM Tab_clientes as cli
	INNER JOIN Tab_telefones_clientes as tel ON cli.codigoCliente = tel.codigoCliente
	INNER JOIN Tab_transacoes_locadora as tl ON tl.clienteTransacao = cli.codigoCliente
	INNER JOIN Tab_locacoes as loc ON loc.transacaoLocacao = loc.transacaoLocacao
	INNER JOIN Tab_copias_video as cv ON cv.numeroCopia = il.copiaLocada
	WHERE cv.tituloCopia NOT IN (select tituloShow FROM Tab_shows)
	ORDER BY nomeCliente
	

-- 10. Cópias de títulos de filmes que foram reservadas e que acabaram não sendo locadas. 
-- >número da reserva,----------------------------
-- >cópia reservada, -----------------------------
-- >cliente que fez a reserva, -------------------
-- >nome do filme reservado e não locado. 

SELECT transacaoReserva,copiaReservada,nomeCliente,nomeTitulo
FROM Tab_reservas as res
	INNER JOIN Tab_transacoes_locadora as tl ON res.transacaoReserva = tl.numeroTransacao
	INNER JOIN Tab_itens_reservas as ir ON ir.transacaoReserva = tl.numeroTransacao
	INNER JOIN Tab_clientes as cli ON tl.clienteTransacao = cli.codigoCliente
	INNER JOIN Tab_copias_video as cv ON cv.numeroCopia = ir.copiaReservada
	INNER JOIN Tab_titulos_video as tv ON cv.tituloCopia = tv.codigoTitulo
	WHERE transacaoReserva NOT IN (select transacaoReserva from Tab_itens_locacoes) 


