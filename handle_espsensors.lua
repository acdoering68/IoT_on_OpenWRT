
function handle_request(env)
    h = "Default"
    uhttpd.send("Status: 200 OK\r\n")
    uhttpd.send("Content-Type: text/plain\r\n\r\n")
    uhttpd.send("OK\n")
    h = env["query_string"]
    uhttpd.send("H=",h)
    resfile = io.open("/www/espsensors_res.txt","a")
    resfile:write("New Data ",os.time(),env["QUERY_STRING"],"\n")
    resfile:close()
end

