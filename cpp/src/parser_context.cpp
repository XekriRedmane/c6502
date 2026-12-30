// The scopes, the typedef-aware lexer, and the rewording of syntax
// errors of the parser (parser_context.h).
#include "parser_context.h"

#include <algorithm>
#include <utility>

#include "lexer.h"
#include "pyrepr.h"

namespace c6502::parser {

namespace {

int terminal(const lark_table::Table& table, std::string_view name) {
  const int s = lark::symbol_of(table, name);
  if (s < 0) {
    throw InternalError("parser_context: no terminal " + std::string(name));
  }
  return s;
}

// The start of the names `declare_tag` makes up, which go on with a
// number, a `.`, and the source's name.
constexpr std::string_view kRenamedTag = "@tag";

}  // namespace

// --- TagHead ---

TagHead::TagHead(const lark_table::Table& table)
    : struct_(terminal(table, "STRUCT")),
      union_(terminal(table, "UNION")),
      enum_kw_(terminal(table, "ENUM")),
      lparen_(terminal(table, "LPAREN")),
      rparen_(terminal(table, "RPAREN")),
      colon_(terminal(table, "COLON")),
      attr_open_(terminal(table, "ATTR_OPEN")),
      lbracket_(terminal(table, "LBRACKET")),
      rbracket_(terminal(table, "RBRACKET")),
      identifier_(terminal(table, "IDENTIFIER")),
      lbrace_(terminal(table, "LBRACE")) {
  for (std::string_view name :
       {"INT", "LONG", "SHORT", "SIGNED", "UNSIGNED", "FLOAT", "DOUBLE", "CHAR", "BOOL",
        "ALT_BOOL", "VOID", "BITINT", "TYPEDEF_NAME", "TYPEOF", "TYPEOF_UNQUAL", "CONST",
        "VOLATILE", "RESTRICT"}) {
    type_tokens_.push_back(terminal(table, name));
  }
}

bool TagHead::is_type_token(int kind) const {
  return std::find(type_tokens_.begin(), type_tokens_.end(), kind) != type_tokens_.end();
}

bool TagHead::step(int kind) {
  type_ended_ = false;
  if (kind == struct_ || kind == union_ || kind == enum_kw_) {
    active_ = true, depth_ = 0, tagged_ = false;
    enum_ = kind == enum_kw_;
    parens_.reset();
    return false;
  }
  if (!active_) {
    return false;
  }
  if (parens_) {
    if (*parens_ != 0) {
      *parens_ += kind == lparen_ ? 1 : kind == rparen_ ? -1 : 0;
      return false;
    }
    if (kind == lparen_) {
      parens_ = 1;
      return false;
    }
    if (is_type_token(kind)) {
      return false;
    }
    active_ = false, type_ended_ = true;
    return kind == lbrace_;
  }
  if (kind == colon_ && enum_ && depth_ == 0) {
    parens_ = 0;
    return false;
  }
  if (depth_ != 0 || kind == attr_open_) {
    if (kind == attr_open_) {
      depth_ += 2;
    } else if (kind == lbracket_) {
      depth_ += 1;
    } else if (kind == rbracket_) {
      depth_ -= 1;
    }
    return false;
  }
  if (kind == identifier_ && !tagged_) {
    tagged_ = true;
    return false;
  }
  active_ = false;
  return kind == lbrace_;
}

// --- ParseContext ---

ParseContext::ParseContext(const lark_table::Table& table) : tag_head(table) {
  scopes.push_back(std::make_shared<Scope>());
}

ScopePtr ParseContext::push_scope() {
  auto scope = std::make_shared<Scope>();
  scopes.push_back(scope);
  return scope;
}

ScopePtr ParseContext::push_statement_scope() {
  ScopePtr scope = push_scope();
  scope->statement = true;
  return scope;
}

std::vector<c99_ast::Type_declaration> ParseContext::take_struct_decls() {
  return std::exchange(struct_decls, {});
}

void ParseContext::brace_opens_no_scope() {
  if (brace_scopes.back() != nullptr) {
    remove_scope(brace_scopes.back());
    brace_scopes.back() = nullptr;
  }
  body_scope = nullptr;
}

void ParseContext::remove_scope(const ScopePtr& scope) {
  for (std::size_t i = scopes.size() - 1; i > 0; --i) {
    if (scopes[i] == scope) {
      scopes.erase(scopes.begin() + static_cast<std::ptrdiff_t>(i));
      return;
    }
  }
}

const Binding* ParseContext::lookup(std::string_view name) const {
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (const Binding* b = (*it)->names.find(name)) {
      return b;
    }
  }
  return nullptr;
}

ScopePtr ParseContext::tag_scope(std::string_view ast_tag) const {
  const std::string tag = source_tag(ast_tag);
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    const auto found = (*it)->tags.find(tag);
    if (found != (*it)->tags.end() && found->second == ast_tag) {
      return *it;
    }
  }
  return nullptr;
}

std::optional<bool> ParseContext::tag_is_enum(std::string_view tag) const {
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if ((*it)->enum_tags.contains(tag)) {
      return true;
    }
    if ((*it)->tags.contains(tag)) {
      return false;
    }
  }
  return std::nullopt;
}

const c99_ast::Type_data_type& ParseContext::enum_tag_type(std::string_view tag) const {
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (const EnumTag* e = (*it)->enum_tags.find(tag)) {
      return e->data_type;
    }
  }
  throw InternalError("no enum " + pyrepr::string(tag) + " in scope");
}

void ParseContext::declare(const std::string& name, Binding binding, ScopePtr scope) {
  if (scope == nullptr) {
    scope = scopes.back();
  }
  if (const Binding* old = scope->names.find(name)) {
    if (old->is_enumerator() || binding.is_enumerator()) {
      throw ParserError(pyrepr::string(name) +
                        " is declared again in the same scope, and one of the declarations "
                        "is an enumeration constant");
    }
    if (old->is_typedef() != binding.is_typedef()) {
      throw ParserError(pyrepr::string(name) +
                        " is declared both as a typedef name and as an object or function in "
                        "the same scope");
    }
    if (binding.is_typedef() && !(*old->data_type == *binding.data_type)) {
      throw ParserError("typedef " + pyrepr::string(name) +
                        " is declared again with a different type");
    }
  }
  scope->names.insert_or_assign(name, std::move(binding));
}

std::string ParseContext::declare_tag(const std::string& tag, ScopePtr scope) {
  if (scope == nullptr) {
    scope = scopes.back();
  }
  if (const auto it = scope->tags.find(tag); it != scope->tags.end()) {
    return it->second;
  }
  if (scope->introduced.contains(tag)) {
    return introduce_tag(tag);
  }
  const bool hides = std::any_of(scopes.begin(), scopes.end(),
                                 [&](const ScopePtr& s) { return s->tags.contains(tag); });
  std::string name = tag;
  if (hides || scope->statement || scope->prototype) {
    ++renamed_tags;
    name = std::string(kRenamedTag) + std::to_string(renamed_tags) + "." + tag;
  }
  scope->tags.emplace(tag, name);
  return name;
}

std::string ParseContext::introduce_tag(const std::string& tag) {
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (const auto found = (*it)->tags.find(tag); found != (*it)->tags.end()) {
      return found->second;
    }
  }
  auto it = scopes.rbegin();
  while ((*it)->prototype) {
    (*it)->introduced.insert(tag);
    ++it;
  }
  return declare_tag(tag, *it);
}

std::string source_tag(std::string_view ast_tag) {
  if (ast_tag.starts_with(kRenamedTag)) {
    ast_tag.remove_prefix(ast_tag.find('.') + 1);
  }
  return std::string(ast_tag);
}

std::string with_source_tags(std::string message) {
  for (std::size_t at = 0; (at = message.find(kRenamedTag, at)) != std::string::npos;) {
    std::size_t end = at + kRenamedTag.size();
    while (end < message.size() && message[end] >= '0' && message[end] <= '9') {
      ++end;
    }
    if (end < message.size() && message[end] == '.') {
      message.erase(at, end + 1 - at);
    } else {
      at = end;
    }
  }
  return message;
}

// --- TokenStream ---

TokenStream::TokenStream(std::string_view source, ParseContext& ctx, std::string_view start,
                         StreamHooks hooks)
    : table_(lark_table::c99_table()),
      source_(source),
      text_(lark::decode_utf8(source)),
      ctx_(ctx),
      lexer_(text_, table_),
      recognizer_(table_, start),
      hooks_(std::move(hooks)),
      identifier_(terminal(table_, "IDENTIFIER")),
      typedef_name_(terminal(table_, "TYPEDEF_NAME")),
      lbrace_(terminal(table_, "LBRACE")),
      rbrace_(terminal(table_, "RBRACE")),
      for_(terminal(table_, "FOR")),
      auto_(terminal(table_, "AUTO")),
      return_(terminal(table_, "RETURN")) {
  for (std::string_view name : {"CONST", "VOLATILE", "RESTRICT", "STATIC", "EXTERN", "REGISTER",
                                "CONSTEXPR", "THREAD_LOCAL", "ALT_THREAD_LOCAL"}) {
    after_auto_kinds_.push_back(terminal(table_, name));
  }
  if (!hooks_.typedef_query) {
    hooks_.typedef_query = [this](const TokenStream&, std::string_view name, bool) {
      const Binding* b = ctx_.lookup(name);
      return b != nullptr && b->is_typedef();
    };
  }
  lex_next();
}

bool TokenStream::declares_inferred(const lark::Token& name) const {
  if (!after_auto_) {
    return false;
  }
  std::size_t at = name.end_pos;
  const auto skip_space = [&] {
    while (at < text_.size() && (text_[at] == U' ' || text_[at] == U'\t' || text_[at] == U'\n' ||
                                 text_[at] == U'\r' || text_[at] == U'\f' || text_[at] == U'\v')) {
      ++at;
    }
  };
  skip_space();
  // An attribute specifier sequence after the name appertains to the
  // object it declares (C23 §6.7.7.1p5), as in `auto T [[maybe_unused]]
  // = 1;`. Its brackets are skipped as balanced, and a string literal in
  // an attribute's arguments whole.
  while (at + 1 < text_.size() && text_[at] == U'[' && text_[at + 1] == U'[') {
    int depth = 0;
    do {
      if (text_[at] == U'"') {
        for (++at; at < text_.size() && text_[at] != U'"'; ++at) {
          at += text_[at] == U'\\' ? 1 : 0;
        }
      } else if (text_[at] == U'[') {
        ++depth;
      } else if (text_[at] == U']') {
        --depth;
      }
      ++at;
    } while (at < text_.size() && depth > 0);
    skip_space();
  }
  return at < text_.size() && text_[at] == U'=' && (at + 1 >= text_.size() || text_[at + 1] != U'=');
}

bool TokenStream::names_label(const lark::Token& name) const {
  if (!recognizer_.can_shift(return_)) {
    return false;
  }
  std::size_t at = name.end_pos;
  while (at < text_.size() && (text_[at] == U' ' || text_[at] == U'\t' || text_[at] == U'\n' ||
                               text_[at] == U'\r' || text_[at] == U'\f' || text_[at] == U'\v')) {
    ++at;
  }
  return at < text_.size() && text_[at] == U':';
}

void TokenStream::lex_next() {
  std::optional<lark::Token> lt = lexer_.next_token();
  if (!lt) {
    // Lark's lexer ends, and the parser feeds `$END` at the last token's
    // position. Nothing in the context changes.
    lookahead_ = lark::end_token(last_real_ ? &*last_real_ : nullptr);
    at_end_ = true;
    return;
  }
  if (lexer::is_number_terminal(lt->type, table_)) {
    lexer::check_number(text_, *lt, table_);
  }
  ctx_.body_scope = nullptr;
  retyped_at_lex_ = false;
  if (lt->type == identifier_ && hooks_.typedef_query(*this, lt->value, false) &&
      recognizer_.can_shift(typedef_name_) && !declares_inferred(*lt) && !names_label(*lt)) {
    // Lark's `Token.new_borrow_pos` makes a new token, so the lexer's
    // `last_token` stays the IDENTIFIER.
    lt->type = typedef_name_;
    retyped_at_lex_ = true;
  }
  const int kind = lt->type;
  // Retyped first, so `TagHead` can tell a typedef name in an enum's
  // underlying type from the declarator after it.
  const bool tag_body = ctx_.tag_head.step(kind);
  if (kind == lbrace_) {
    if (tag_body) {
      ctx_.brace_scopes.push_back(nullptr);
    } else {
      ScopePtr scope = ctx_.push_scope();
      ctx_.brace_scopes.push_back(scope);
      ctx_.body_scope = scope;
    }
  } else if (kind == rbrace_) {
    if (!ctx_.brace_scopes.empty()) {
      ScopePtr scope = ctx_.brace_scopes.back();
      ctx_.brace_scopes.pop_back();
      if (scope != nullptr) {
        ctx_.remove_scope(scope);
      }
    }
  } else if (kind == for_) {
    ctx_.for_scopes.push_back(ctx_.push_statement_scope());
  }
  ctx_.recent = {ctx_.recent.second, kind};
  after_auto_ = kind == auto_ || (after_auto_ && std::find(after_auto_kinds_.begin(),
                                                           after_auto_kinds_.end(),
                                                           kind) != after_auto_kinds_.end());
  lookahead_ = std::move(*lt);
  last_real_ = lookahead_;
  ++lexed_;
}

lark::Token TokenStream::take() {
  lark::Token t = lookahead_;
  if (at_end_) {
    recognizer_.feed_end(t, hooks_.reduce_hook);
    return t;
  }
  recognizer_.feed(lookahead_, hooks_.reduce_hook);
  t = lookahead_;
  lex_next();
  return t;
}

void TokenStream::retype_lookahead(int rule_origin, const std::vector<std::uint16_t>& stack) {
  // At the end of the text the latest token is the last one lexed,
  // which the parser has already shifted, so retyping it changes
  // nothing.
  if (at_end_ || lookahead_.type != identifier_) {
    return;
  }
  if (!hooks_.typedef_query(*this, lookahead_.value, true)) {
    return;
  }
  // The reduction in progress has popped its children's states but not
  // yet pushed the state for `rule_origin`.
  std::vector<std::uint16_t> s = stack;
  s.push_back(static_cast<std::uint16_t>(recognizer_.action_for(s.back(), rule_origin)));
  if (lark::Recognizer::can_shift_from(std::move(s), typedef_name_, table_)) {
    lookahead_.type = typedef_name_;
    // The token changes in place, and it is the lexer's `last_token`,
    // since it wasn't retyped when it was lexed.
    lexer_.set_last_token_type(typedef_name_);
  }
}

void TokenStream::retype_after_scope() {
  if (at_end_ || lookahead_.type != identifier_ ||
      !hooks_.typedef_query(*this, lookahead_.value, true) ||
      !recognizer_.can_shift(typedef_name_) || names_label(lookahead_)) {
    return;
  }
  lookahead_.type = typedef_name_;
  lexer_.set_last_token_type(typedef_name_);
}

void TokenStream::pop_for_scope() {
  // When another `for` follows the loop, the lexer has already pushed
  // the scope of that one.
  const auto ended = ctx_.for_scopes.end() - (lookahead_.type == for_ ? 2 : 1);
  ctx_.remove_scope(*ended);
  ctx_.for_scopes.erase(ended);
}

void TokenStream::end_for_scope() {
  pop_for_scope();
  if (at_end_) {
    return;
  }
  if (lookahead_.type == typedef_name_ && !hooks_.typedef_query(*this, lookahead_.value, true)) {
    lookahead_.type = identifier_;
    lexer_.set_last_token_type(identifier_);
  }
  // Lark makes one rule of each form of the loop, with and without its
  // condition and its step, and gives each the alias `for_stmt`.
  int for_rule = -1;
  const bool reduced = recognizer_.reduce_through(lookahead_, [&](int rule) {
    if (std::string_view(table_.rule_alias[static_cast<std::size_t>(rule)]) == "for_stmt") {
      for_rule = rule;
      return true;
    }
    return false;
  });
  if (!reduced) {
    throw InternalError("end_for_scope: the lookahead doesn't end a for statement");
  }
  // The full reduction left the goto on `unlabeled_stmt` on the stack,
  // where the lookahead is retyped.
  std::vector<std::uint16_t> s = recognizer_.stack();
  s.pop_back();
  retype_lookahead(table_.rule_origin[static_cast<std::size_t>(for_rule)], s);
}

// --- The syntax errors ---

namespace {

// The keywords C23 added (§6.4.1) that a C99 program could have used as
// names, by their terminals in the C grammar.
constexpr std::string_view kC23KeywordTerminals[] = {
    "BOOL", "TRUE", "FALSE", "NULLPTR", "CONSTEXPR", "THREAD_LOCAL", "TYPEOF", "TYPEOF_UNQUAL",
    "STATIC_ASSERT", "ALIGNAS", "ALIGNOF",
};

// Returns the message for the syntax error `e` when it's on a static
// assertion's keyword right after a `]`, as in `[[maybe_unused]]
// static_assert(1);`, and nothing for any other error. An identifier
// can follow attributes, so `c23_keyword_as_name` matches this error
// too, and `raise_syntax_error` tries this function before it.
std::optional<std::string> static_assert_after_bracket(const lark::UnexpectedToken& e,
                                                       const ParseContext& ctx) {
  const lark_table::Table& table = lark_table::c99_table();
  const std::string_view type = table.name(e.token().type);
  const int before = ctx.recent.first;
  if ((type != "STATIC_ASSERT" && type != "ALT_STATIC_ASSERT") || before < 0 ||
      table.name(before) != "RBRACKET") {
    return std::nullopt;
  }
  return "line " + std::to_string(e.line()) + ", column " + std::to_string(e.column()) + ": `" +
         e.token().value +
         "` begins a declaration of its own, which takes no attributes (C23 §6.7.11)";
}

}  // namespace

std::optional<std::string> c23_keyword_as_name(const lark::UnexpectedToken& e,
                                               const ParseContext& ctx) {
  const lark_table::Table& table = lark_table::c99_table();
  const std::string_view type = table.name(e.token().type);
  const int before = ctx.recent.first;
  const std::string_view before_name = before < 0 ? std::string_view{} : table.name(before);
  std::string keyword;
  if (std::find(std::begin(kC23KeywordTerminals), std::end(kC23KeywordTerminals), type) !=
          std::end(kC23KeywordTerminals) &&
      e.expects("IDENTIFIER")) {
    keyword = e.token().value;
  } else if ((before_name == "BOOL" || before_name == "CONSTEXPR" ||
              before_name == "THREAD_LOCAL") &&
             (type == "ASSIGN" || type == "LBRACKET" || type == "COMMA")) {
    keyword = std::string(before_name);
    for (char& c : keyword) {
      c = static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
    }
  } else {
    return std::nullopt;
  }
  return "line " + std::to_string(e.line()) + ", column " + std::to_string(e.column()) + ": `" +
         keyword +
         "` is a keyword in C23 (§6.4.1), so it can't be the name of a variable, function, "
         "parameter, type, tag, member, or label";
}

std::optional<std::string> enum_type_without_list(const lark::UnexpectedToken& e,
                                                  const ParseContext& ctx) {
  if (!ctx.tag_head.type_ended() || !e.expects("LBRACE")) {
    return std::nullopt;
  }
  return "`enum e : T` without a list of constants can only be a whole declaration, `enum e : "
         "T;`, with no storage class, `typedef`, or declarator, and not in a struct, a `for`, a "
         "cast, or `sizeof` (C23 §6.7.3.3). Declare the tag that way, and then name the type as "
         "`enum e`. The parser stopped at " +
         pyrepr::string(e.token().value) + " on line " + std::to_string(e.line());
}

void raise_syntax_error(const CompileError& e, std::string_view source,
                        const ParseContext& ctx) {
  if (const auto* token = dynamic_cast<const lark::UnexpectedToken*>(&e)) {
    std::optional<std::string> message = static_assert_after_bracket(*token, ctx);
    if (!message) {
      message = c23_keyword_as_name(*token, ctx);
    }
    if (!message) {
      message = enum_type_without_list(*token, ctx);
    }
    if (message) {
      throw ParserError(*message);
    }
  }
  if (source.find("__attribute__") != std::string_view::npos) {
    throw ParserError(std::string(e.what()) +
                      "\nc6502 doesn't take GCC's `__attribute__((...))`; it takes C23 "
                      "attributes, such as `[[c6502::zp_abi]]` before a declaration or `uint8_t "
                      "n [[c6502::in_x]]` after a name");
  }
  if (const auto* token = dynamic_cast<const lark::UnexpectedToken*>(&e)) {
    throw *token;
  }
  if (const auto* chars = dynamic_cast<const lark::UnexpectedCharacters*>(&e)) {
    throw *chars;
  }
  throw InternalError("raise_syntax_error: not a syntax error");
}

}  // namespace c6502::parser
