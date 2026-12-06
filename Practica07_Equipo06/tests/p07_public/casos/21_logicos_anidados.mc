bool a = true;
bool b = false;
bool c = true;
if ((a || b) && c) print(1);
b = a && (b || c);
print(b == (a || c));
