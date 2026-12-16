#include "stdafx.h"
#include "FST.h"
#include "Graphs.h"
#include "Lex.h"
#include "Error.h"
#include <cstring>
#include <string>
#include <vector>
#include <stdexcept>
namespace Lexer
{

	bool isLetter(unsigned char c)
	{
		return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
	}

	const char escapeCodes[] = "nrt0\\'\"";
	const char escapeValues[] = { '\n', '\r', '\t', '\0', '\\', '\'', '"' };

	struct Token
	{
		std::string text;
		int line;
		int col;
	};

	bool check(const std::string& s, FST::FST fst)
	{
		std::vector<char> buf(s.begin(), s.end());
		buf.push_back('\0');
		fst.string = buf.data();
		fst.position = -1;
		fst.rstates = new int[fst.nstates];
		memset(fst.rstates, 0xff, sizeof(int) * fst.nstates);
		fst.rstates[0] = 0;

		bool result = FST::execute(fst);
		delete[] fst.rstates;
		return result;
	}

	void addLex(LT::LexTable& lextable, char lexema, const Token& word, int idxTI = LT_TI_NULLIDX,
		IT::IDDATATYPE datatype = IT::NONE, LT::Operator operation = LT::Operator::None)
	{
		LT::Entry e;
		e.lexema[0] = lexema;
		e.sn = word.line;
		e.column = word.col;
		e.idxTI = idxTI;
		e.datatype = datatype;
		e.operation = operation;
		if (lexema == LEX_ID && idxTI == LT_TI_NULLIDX)
			e.unresolvedName = word.text;
		LT::Add(lextable, e);
	}

	std::string nameOf(const IT::Entry& e)
	{
		return std::string(e.id, strnlen(e.id, ID_MAXSIZE));
	}

	IT::Entry makeEntry(const std::string& name, IT::IDDATATYPE dt, IT::IDTYPE t, int firstLE, int scopeId = TI_NULLIDX)
	{
		IT::Entry e;
		memset(&e, 0, sizeof(e));	
		size_t n = name.size() < (size_t)ID_MAXSIZE ? name.size() : (size_t)ID_MAXSIZE;
		memcpy(e.id, name.c_str(), n);
		e.idxfirstLE = firstLE;
		e.iddatatype = dt;
		e.idtype = t;
		e.scopeId = scopeId;
		if (dt == IT::STR) e.value.vstr = {};
		else if (dt == IT::CHAR) e.value.vchar = 0;
		else if (dt == IT::BOOL) e.value.vbool = false;
		else e.value.vint = 0;
		return e;
	}

	int addId(IT::IdTable& t, const IT::Entry& e)
	{
		IT::Add(t, e);
		return t.size - 1;
	}

	int findId(const IT::IdTable& t, const std::string& name, int scopeId)
	{
		for (int i = 0; i < t.size; i++)
		{
			const auto& entry = t.table[i];
			if (entry.idtype != IT::L && entry.scopeId == scopeId && nameOf(entry) == name)
				return i;
		}
		return TI_NULLIDX;
	}

	IT::IDDATATYPE datatypeOf(const std::string& text)
	{
		if (text == "int8") return IT::INT8;
		if (text == "int16") return IT::INT16;
		if (text == "int32") return IT::INT32;
		if (text == "string") return IT::STR;
		if (text == "char") return IT::CHAR;
		if (text == "bool") return IT::BOOL;
		return IT::NONE;
	}

	int findLiteral(IT::IdTable& table, const IT::Entry& literal)
	{
		for (int i = 0; i < table.size; ++i)
		{
			const auto& entry = table.table[i];
			if (entry.idtype != IT::L || entry.iddatatype != literal.iddatatype)
				continue;
			switch (entry.iddatatype)
			{
			case IT::INT32:
				if (entry.value.vint == literal.value.vint) return i;
				break;
			case IT::BOOL:
				if (entry.value.vbool == literal.value.vbool) return i;
				break;
			case IT::CHAR:
				if (entry.value.vchar == literal.value.vchar) return i;
				break;
			case IT::STR:
				if (entry.value.vstr.len == literal.value.vstr.len &&
					memcmp(entry.value.vstr.str, literal.value.vstr.str, literal.value.vstr.len) == 0) return i;
				break;
			}
		}
		return TI_NULLIDX;
	}

	std::string decodeLiteral(const Token& word)
	{
		std::string value;
		for (size_t i = 1; i + 1 < word.text.size(); ++i)
		{
			char c = word.text[i];
			if (c == '\\')
			{
				const char* escape = strchr(escapeCodes, word.text[++i]);
				if (!escape) throw ERROR_THROW_IN(129, word.line, word.col);
				c = escapeValues[escape - escapeCodes];
			}
			value += c;
		}
		return value;
	}

	bool minusIsSign(const std::vector<Token>& words)
	{
		if (words.empty()) return true;
		const std::string& p = words.back().text;
		if (p == ")" || p == "]") return false;
		const auto c = static_cast<unsigned char>(p.front());
		if (c == '\'' || c == '"' || (c >= '0' && c <= '9')) return false;
		if (c == '-' && p.size() > 1) return false;
		if (isLetter(c)) return p == "return" || p == "print" ||
			p == "and" || p == "or" || p == "not" ||
			p == "shl" || p == "shr";
		return true;
	}

	void Run(LT::LexTable& lextable, IT::IdTable& idtable, const In::IN& in, Parm::PARM)
	{
		int lineNumber = 1;
		int colNumber = 1;
		int tokStartCol = 1;
		std::string bufWord;
		char inString = 0;
		bool escaped = false;
		int tokStartLine = 1;
		std::vector<Token> words;

		auto flush = [&]()
		{
			if (!bufWord.empty())
			{
				words.push_back({ bufWord, tokStartLine, tokStartCol });
				bufWord.clear();
			}
		};

		//разбиение текста на слова
		for (int i = 0; in.text[i] != '\0'; i++)
		{
			const unsigned char ch = in.text[i];
			lineNumber = in.positions[i].line;
			colNumber = in.positions[i].col;
			if (bufWord.empty())
			{
				tokStartLine = lineNumber;
				tokStartCol = colNumber;
			}

			if (inString)
			{
				bufWord += (char)ch;
				if (escaped)
					escaped = false;
				else if (ch == '\\')
					escaped = true;
				else if (ch == inString)
				{
					inString = 0;
					flush();
				}
				continue;
			}

			switch (ch)
			{
			case '\n':
			case ' ':
			case '\t':
				flush();
				break;
			case '\'':
			case '"':
				flush();
				tokStartLine = lineNumber;
				tokStartCol = colNumber;
				bufWord += (char)ch;
				inString = (char)ch;
				break;
			case ',': case ';':
			case '{': case '}': case '(': case ')': case '[': case ']':
			case '*': case '/': case '+': case '-':
			case '=': case '<': case '>': case '!':
			{
				flush();
				const char next = (char)in.text[i + 1];
				if (ch == '-' && minusIsSign(words) && next >= '0' && next <= '9')
				{
					tokStartLine = lineNumber;
					tokStartCol = colNumber;
					bufWord += '-';
					break;
				}

				std::string text(1, (char)ch);
				if ((ch == '<' && next == '-') || (ch == '-' && next == '>') ||
					((ch == '=' || ch == '!' || ch == '<' || ch == '>') && next == '='))
				{
					text += next;
					++i;
				}
				words.push_back({ text, lineNumber, colNumber });
				break;
			}
			default:
				bufWord += (char)ch;
				break;
			}
		}
		flush();

		//распознавание слов, заполнение ТЛ и ТИ
		int pendingFunction = TI_NULLIDX;
		int currentScope = TI_NULLIDX;
		bool inParams = false;
		bool expectParams = false;
		int literalCounter = 0;
		int braceDepth = 0;

		const struct
		{
			const FST::FST* automaton;
			char lexema;
		} patterns[] = {
			{ &typeInt8, LEX_TYPE },
			{ &typeInt16, LEX_TYPE },
			{ &typeInt32, LEX_TYPE },
			{ &typeString, LEX_TYPE },
			{ &typeChar, LEX_TYPE },
			{ &typeBool, LEX_TYPE },
			{ &typeFunction, LEX_FUNCTION },
			{ &typeDeclare, LEX_DECLARE },
			{ &typePrint, LEX_PRINT },
			{ &typeRead, LEX_READ },
			{ &typeIs, LEX_IF },
			{ &typeDo, LEX_LEFTBRACE },
			{ &typeDone, LEX_BRACELET },
			{ &typeOtherwise, LEX_OTHERWISE },
			{ &typeShift, LEX_SHIFT },
			{ &typeAnd, LEX_AND },
			{ &typeOr, LEX_OR },
			{ &typeNot, LEX_NOT },
			{ &typeReturn, LEX_RETURN },
			{ &typeMain, LEX_MAIN },
			{ &boolTrue, LEX_LITERAL },
			{ &boolFalse, LEX_LITERAL },
			{ &typeIdentificator, LEX_ID },
			{ &typeStrLiteral, LEX_LITERAL },
			{ &typeCharLiteral, LEX_LITERAL },
			{ &typeNumbLiteral, LEX_LITERAL }
		};

		for (size_t i = 0; i < words.size(); i++)
		{
			const Token& word = words[i];
			const std::string& lex = word.text;
			char lexema = '\0';

			if (lex.size() == 1 && std::strchr("()[];,+-*/=", lex[0]))
				lexema = lex[0];
			else if (lex == "<" || lex == ">" ||
				(lex.size() == 2 && lex[1] == '=' && std::strchr("=!<>", lex[0])))
				lexema = LEX_COMPARE;
			else
			{
				for (const auto& pattern : patterns)
				{
					if (check(lex, *pattern.automaton))
					{
						lexema = pattern.lexema;
						break;
					}
				}
			}

			const bool rejectedQuotedLiteral =
				lexema == '\0' && (lex.front() == '\'' || lex.front() == '"');
			if (rejectedQuotedLiteral)
				lexema = LEX_LITERAL;

			using LT::Operator;
			switch (lexema)
			{
			case LEX_TYPE:
				addLex(lextable, lexema, word, LT_TI_NULLIDX, datatypeOf(lex));
				break;
			case LEX_FUNCTION:
			case LEX_DECLARE:
			case LEX_PRINT:
			case LEX_READ:
			case LEX_IF:
			case LEX_OTHERWISE:
			case LEX_RETURN:
			case LEX_SEMICOLON:
			case LEX_COMMA:
			case '[':
			case ']':
				addLex(lextable, lexema, word);
				break;
			case '+':
				addLex(lextable, LEX_PLUS, word, LT_TI_NULLIDX, IT::NONE, Operator::Add);
				break;
			case '-':
				addLex(lextable, LEX_MINUS, word, LT_TI_NULLIDX, IT::NONE, Operator::Subtract);
				break;
			case '*':
				addLex(lextable, LEX_STAR, word, LT_TI_NULLIDX, IT::NONE, Operator::Multiply);
				break;
			case '/':
				addLex(lextable, LEX_DIRSLASH, word, LT_TI_NULLIDX, IT::NONE, Operator::Divide);
				break;
			case LEX_ASSIGN:
				addLex(lextable, lexema, word, LT_TI_NULLIDX, IT::NONE, Operator::Assign);
				break;
			case LEX_SHIFT:
				addLex(lextable, lexema, word, LT_TI_NULLIDX, IT::NONE,
					lex == "shl" ? Operator::ShiftLeft : Operator::ShiftRight);
				break;
			case LEX_COMPARE:
			{
				Operator operation = Operator::None;
				switch (lex[0])
				{
				case '=': operation = Operator::Equal; break;
				case '!': operation = Operator::NotEqual; break;
				case '<': operation = lex.size() == 1 ? Operator::Less : Operator::LessEqual; break;
				case '>': operation = lex.size() == 1 ? Operator::Greater : Operator::GreaterEqual; break;
				}
				addLex(lextable, lexema, word, LT_TI_NULLIDX, IT::NONE, operation);
				break;
			}
			case LEX_AND:
				addLex(lextable, lexema, word, LT_TI_NULLIDX, IT::NONE, Operator::And);
				break;
			case LEX_OR:
				addLex(lextable, lexema, word, LT_TI_NULLIDX, IT::NONE, Operator::Or);
				break;
			case LEX_NOT:
				addLex(lextable, lexema, word, LT_TI_NULLIDX, IT::NONE, Operator::Not);
				break;
			case LEX_LEFTBRACE:
				addLex(lextable, LEX_LEFTBRACE, word);
				++braceDepth;
				if (pendingFunction != TI_NULLIDX)
				{
					currentScope = pendingFunction;
					pendingFunction = TI_NULLIDX;
				}
				break;
			case LEX_BRACELET:
				addLex(lextable, LEX_BRACELET, word);
				if (braceDepth > 0 && --braceDepth == 0)
					currentScope = TI_NULLIDX;
				break;
			case LEX_LEFTHESIS:
				addLex(lextable, LEX_LEFTHESIS, word);
				if (expectParams)
				{
					inParams = true;
					expectParams = false;
				}
				break;
			case LEX_RiGHTHESIS:
				addLex(lextable, LEX_RiGHTHESIS, word);
				inParams = false;
				break;
			case LEX_MAIN:
			case LEX_ID:
			{
				std::string finalId = lex.substr(0, ID_MAXSIZE);
				const IT::IDDATATYPE iddatatype = i >= 1 ? datatypeOf(words[i - 1].text) : IT::NONE;
				const bool prevIsType = iddatatype != IT::NONE;
				int idx = TI_NULLIDX;

				if (prevIsType && i >= 2 && words[i - 2].text == "func")
				{
					idx = addId(idtable, makeEntry(finalId, iddatatype, IT::F, lextable.size));
					pendingFunction = idx;
					expectParams = true;
				}
				else if (prevIsType && i >= 2 && words[i - 2].text == "dec")
				{
					const int scopeId = inParams ? pendingFunction : currentScope;
					idx = addId(idtable, makeEntry(finalId, iddatatype,
						inParams ? IT::P : IT::V, lextable.size, scopeId));
				}
				else
				{
					idx = findId(idtable, finalId, currentScope);
					if (idx == TI_NULLIDX && currentScope != TI_NULLIDX)
						idx = findId(idtable, finalId, TI_NULLIDX);
					if (idx < 0 && (finalId == "str_compare" || finalId == "str_concat"))
					{
						const auto type = finalId == "str_compare" ? IT::INT16 : IT::STR;
						idx = addId(idtable, makeEntry(finalId, type, IT::F, lextable.size));
					}
				}
				addLex(lextable, lexema, word, idx);
				break;
			}
			case LEX_LITERAL:
			{
				auto datatype = IT::INT32;
				if (lex.front() == '"') datatype = IT::STR;
				else if (lex.front() == '\'') datatype = IT::CHAR;
				else if (lex == "t" || lex == "f") datatype = IT::BOOL;

				auto ent = makeEntry("L" + std::to_string(literalCounter), datatype, IT::L, lextable.size);
				if (datatype == IT::STR || datatype == IT::CHAR)
				{
					const std::string value = decodeLiteral(word);
					if (datatype == IT::CHAR && value.size() != 1)
						throw ERROR_THROW_IN(130, word.line, word.col);
					if (rejectedQuotedLiteral)
						throw ERROR_THROW_IN(111, word.line, word.col);
					if (datatype == IT::CHAR)
						ent.value.vchar = static_cast<unsigned char>(value[0]);
					else
					{
						if (value.size() > TI_STR_MAXSIZE) throw ERROR_THROW_IN(124, word.line, word.col);
						ent.value.vstr.len = static_cast<unsigned int>(value.size());
						memcpy(ent.value.vstr.str, value.data(), value.size());
					}
				}
				else if (datatype == IT::BOOL)
					ent.value.vbool = lex == "t";
				else
				{
					long long val = 0;
					try { val = std::stoll(lex); }
					catch (const std::out_of_range&) { throw ERROR_THROW_IN(123, word.line, word.col); }
					if (val < -2147483648LL || val > 2147483647LL)
						throw ERROR_THROW_IN(123, word.line, word.col);
					ent.value.vint = static_cast<int>(val);
				}

				int idx = findLiteral(idtable, ent);
				if (idx < 0)
				{
					idx = addId(idtable, ent);
					++literalCounter;
				}
				addLex(lextable, LEX_LITERAL, word, idx, datatype);
				break;
			}
			default:
				throw ERROR_THROW_IN(120, word.line, word.col);
			}
		}
	}
}